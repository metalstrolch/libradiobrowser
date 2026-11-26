
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libxml/xpath.h>
#include <list>
#include <cstring>
#include <malloc.h>
#include <functional>

#include "libradiobrowser.h"
#include "radiobrowseritem.h"
#include "xmlparser.h"
#include "getinmemory.h"

//#define ROOT_URL "http://de1.api.radio-browser.info/xml/stations/byname/"
#define ROOT_URL "http://de1.api.radio-browser.info/xml/countries"
//#define ROOT_URL "http://de1.api.radio-browser.info/xml/states/DE/"
//#define ROOT_URL "http://de1.api.radio-browser.info/xml/codecs/"

using std::list;

static int urlAddParameter(xmlChar ** url, const xmlChar * parameter)
{
    if((url == nullptr) || (parameter == nullptr))
    {
    	return 0;
    }
    int len = xmlStrlen(*url) + xmlStrlen(parameter) + 10;
    xmlChar * newurl = (xmlChar*) xmlMalloc(len +1);
    newurl[0] = 0;

    if(xmlStrchr (*url, '?')== NULL) {
        xmlStrPrintf(newurl, len, "%s?%s", *url, parameter);
    } else {
        xmlStrPrintf(newurl, len, "%s&%s", *url, parameter);
    }
    xmlFree(*url);
    *url = newurl;
    return (xmlStrlen(*url));
}


static xmlXPathObjectPtr getnodeset (xmlDocPtr doc, xmlChar *xpath) {
    xmlXPathContextPtr context;
    xmlXPathObjectPtr result;

    context = xmlXPathNewContext(doc);
    if (context == NULL) {
        printf("Error in xmlXPathNewContext\n");
        return NULL;
    }
    result = xmlXPathEvalExpression(xpath, context);
    xmlXPathFreeContext(context);
    if (result == NULL) {
        printf("Error in xmlXPathEvalExpression\n");
        return NULL;
    }
    if(xmlXPathNodeSetIsEmpty(result->nodesetval)) {
        xmlXPathFreeObject(result);
        //printf("No result\n");
        return NULL;
    }
    return result;
}

static void forAllObjects( xmlDocPtr doc, xmlChar * xpath, std::function<void(const xmlNodePtr)> callback)
{
	    /* Got it parsed. Check what's there */
            xmlXPathObjectPtr result;

            /* First of all, find and decode station objects */
            result = getnodeset (doc, xpath);
            if(result) {
                xmlNodeSetPtr nodeset;
                int i;
                nodeset = result->nodesetval;
                /* iterate through all nodes that match our expression */
                for(i=0; i < nodeset->nodeNr; i++) {
                    if(nodeset->nodeTab[i] != NULL) {
		        callback(nodeset->nodeTab[i]);
                    }
                }
                xmlXPathFreeObject (result);
            }
}

radiobrowser::radiobrowser()
{
    getinmemory_init();
    xmlparser_init();
}

radiobrowser::~radiobrowser()
{
    xmlparser_exit();
    getinmemory_exit();
}

static void create_root_list(list <radiobrowseritem *>* itemlist)
{
    auto item = new radiobrowsersimple("countries", "http://de1.api.radio-browser.info/xml/countries", nullptr);
    itemlist->push_back(item);
    item = new radiobrowsersimple("codecs", "http://de1.api.radio-browser.info/xml/codecs/", nullptr);
    itemlist->push_back(item);
    item = new radiobrowsersimple("tags", "http://de1.api.radio-browser.info/xml/tags/", nullptr);
    itemlist->push_back(item);
}

list <radiobrowseritem *> * radiobrowser::browse (radiobrowseritem * base, int startitem, int enditem, int *count)
{
    if((base != NULL) && (base->playable)) {
        return NULL;
    }
    bool first=true;
    const xmlChar * url = nullptr;
    const xmlChar * order = nullptr;
    struct MemoryStruct memory = {nullptr,0};
    xmlDocPtr doc = nullptr;
    list <radiobrowseritem *> * itemlist = new list<radiobrowseritem *>;
    int a;
    xmlChar * realurl = nullptr;

    if(base != NULL) {
        url = base->nextUrl();
	order = base->order();
    }
    if(url == nullptr) {
        url = (const xmlChar *) ROOT_URL;
	order = (xmlChar *) "name";
	create_root_list(itemlist);
	return itemlist;
    }
    realurl = (xmlChar *) xmlMalloc(xmlStrlen(url) +1);
    xmlStrPrintf(realurl, xmlStrlen(url) + 1, "%s", url);
    if(order != nullptr)
    {
        xmlChar orderstring[101];
	xmlStrPrintf(orderstring, 100, "order=%s", order);
        urlAddParameter(&realurl, orderstring);
    }
    urlAddParameter(&realurl, (xmlChar *) "hidebroken=true");
    if((startitem > 0) && (enditem > 0) && (enditem > startitem))
    {
        xmlChar offset[101];
	xmlStrPrintf(offset, 100, "offset=%d", startitem -1);
        urlAddParameter(&realurl, offset);
        xmlChar limit[101];
	xmlStrPrintf(limit, 100, "limit=%d", enditem - startitem);
        urlAddParameter(&realurl, limit);
    }
    fprintf(stderr, "url==%s\n", realurl);

    getinmemory((const char *)realurl, &memory);
    // Got the answer xml in memory.memory. Try to parse it
    xmlFree(realurl);
    if(base != nullptr)
    {
        if(base->backUrl() != nullptr)
	{
            itemlist->push_back(new radiobrowsersimple("<<", (char *) base->backUrl(), nullptr));
	}
	else
	{
            itemlist->push_back(new radiobrowsersimple("<<", nullptr, nullptr));
	}
    }
    if(memory.memory != NULL) {
        /* try to parse the result in xml structure */
        doc = xmlparser (&memory);
        if(doc != NULL) {
            forAllObjects(doc, (xmlChar*) "//result//station", [this, doc, itemlist, url](const xmlNodePtr node)
	    {
	        //Parse station object
		auto station = new radiobrowserstation (doc, node, url);
		itemlist->push_back(station);
	    });
            forAllObjects(doc, (xmlChar*) "//result//language", [this, doc, itemlist, url](const xmlNodePtr node)
	    {
	        //Parse language object
		auto object = new radiobrowserlanguage (doc, node, url);
		itemlist->push_back(object);
	    });
            forAllObjects(doc, (xmlChar*) "//result//tag", [this, doc, itemlist, url](const xmlNodePtr node)
	    {
	        //Parse language object
		auto object = new radiobrowsertag (doc, node, url);
		itemlist->push_back(object);
	    });
            forAllObjects(doc, (xmlChar*) "//result//state", [this, doc, itemlist, url, &first](const xmlNodePtr node)
	    {
	        //Parse language object
		auto object = new radiobrowserstate (doc, node, url);
		if(first)
		{
		    //Add "" object first
		    xmlChar buffer[200];
		    xmlStrPrintf(buffer, 200, "http://de1.api.radio-browser.info/xml/stations/search?countrycode=%s", object->countrycode);
		    auto empty = new radiobrowsersimple("All", (char*)buffer, (char*)url);
		    itemlist->push_back(empty);
		    first = false;
		}
		itemlist->push_back(object);
	    });
            forAllObjects(doc, (xmlChar*) "//result//codec", [this, doc, itemlist, url](const xmlNodePtr node)
	    {
	        //Parse language object
		auto object = new radiobrowsercodec (doc, node, url);
		itemlist->push_back(object);
	    });
            xmlFreeDoc(doc);
	}
        free(memory.memory);
    }
    if(count != nullptr)
    {
        *count = itemlist->size();
    }
    return itemlist;
}

void radiobrowser::delete_itemlist (list <radiobrowseritem*> * items)
{
    list <radiobrowseritem *> :: iterator it;
    for ( it=items->begin() ; it != items->end(); it++ ) {
        delete (*it);
    }
    delete items;
}

