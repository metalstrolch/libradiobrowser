#include <libxml/parser.h>
#include <libxml/tree.h>
#include "libradiobrowser.h"
#include "radiobrowseritem.h"

#include <cstring>
#include <malloc.h>
#include <curl/curl.h>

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

radiobrowseritem::~radiobrowseritem() {
};

radiobrowserstation::radiobrowserstation(xmlDocPtr doc, xmlNodePtr item, const xmlChar * mback)
{
    if((doc == nullptr) || (item == nullptr))
    {
        fprintf(stderr, "nable to create station object. Xml node empty");
        return;
    }
    stationuuid = xmlGetProp(item, (const xmlChar*)"stationuuid");
    name = xmlGetProp(item, (const xmlChar*)"name");
    url = xmlGetProp(item, (const xmlChar*)"url");
    url_resolved = xmlGetProp(item, (const xmlChar*)"url_resolved");
    countrycode = xmlGetProp(item, (const xmlChar*)"countrycode");
    state = xmlGetProp(item, (const xmlChar*)"state");
    codec = xmlGetProp(item, (const xmlChar*)"codec");
    
    back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
    xmlStrPrintf(back, xmlStrlen((xmlChar*)mback), "%s", mback);

    playable = true;
}

radiobrowserstation::~radiobrowserstation()
{
    if(stationuuid != nullptr)
    	xmlFree(stationuuid);
    if(name != nullptr)
    	xmlFree(name);
    if(url != nullptr)
    	xmlFree(url);
    if(url_resolved != nullptr)
    	xmlFree(url_resolved);
}

int radiobrowserstation::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char [200];
    (*buffer)[0] = 0;

    snprintf(*buffer, 200,  "%s | %s | %s | %s | %s ", name, countrycode, state, codec, url);
    (*buffer)[199] = 0;
    return strlen(*buffer);

}

const xmlChar * radiobrowserstation::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowserstation::backUrl ()
{
    return nullptr;
}

const xmlChar * radiobrowserstation::order ()
{
    return ordervalue;
}

//#define URL_BYCOUNTRY "http://de1.api.radio-browser.info/xml/stations/bycountrycodeexact"
#define URL_BYCOUNTRY "http://de1.api.radio-browser.info/xml/states"
radiobrowserlanguage::radiobrowserlanguage(xmlDocPtr doc, xmlNodePtr item, const xmlChar * mback)
{
    if((doc == nullptr) || (item == nullptr))
    {
        fprintf(stderr, "nable to create station object. Xml node empty");
        return;
    }
    name = xmlGetProp(item, (const xmlChar*)"name");
    iso_3166_1 = xmlGetProp(item, (const xmlChar*)"iso_3166_1");
    char * escapediso_3166_1= curl_easy_escape(NULL, (char *)iso_3166_1, 0);
    stationcount = xmlGetProp(item, (const xmlChar*)"stationcount");
    url = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)URL_BYCOUNTRY) + xmlStrlen((xmlChar*)escapediso_3166_1) + 10);
    xmlStrPrintf(url, xmlStrlen((xmlChar*)URL_BYCOUNTRY) + xmlStrlen((xmlChar*)escapediso_3166_1) + 10, "%s/%s/", URL_BYCOUNTRY, escapediso_3166_1);
    back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
    xmlStrPrintf(back, xmlStrlen((xmlChar*)mback) + 1, "%s", mback);

    curl_free(escapediso_3166_1);

    playable = false;
}

radiobrowserlanguage::~radiobrowserlanguage()
{
    if(name != nullptr)
    	xmlFree(name);
    if(iso_3166_1 != nullptr)
    	xmlFree(iso_3166_1);
    if(stationcount != nullptr)
    	xmlFree(stationcount);
    if(url != nullptr)
    	xmlFree(url);
    if(back != nullptr)
    	xmlFree(back);
}

int radiobrowserlanguage::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char[200];
    (*buffer)[0] = 0;

    snprintf(*buffer, 200,  "%s | %s | %s ", name, iso_3166_1, stationcount);
    (*buffer)[199] = 0;
    return strlen(*buffer);

}

const xmlChar * radiobrowserlanguage::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowserlanguage::backUrl ()
{
    return back;
}

const xmlChar * radiobrowserlanguage::order ()
{
    return ordervalue;
}

#define URL_BYSTATE "http://de1.api.radio-browser.info/xml/stations/search"
radiobrowserstate::radiobrowserstate(xmlDocPtr doc, xmlNodePtr item, const xmlChar * mback)
{
    if((doc == nullptr) || (item == nullptr))
    {
        fprintf(stderr, "unable to create station object. Xml node empty");
        return;
    }
    name = xmlGetProp(item, (const xmlChar*)"name");
    char * escapedname = curl_easy_escape(NULL, (char *)name, 0);
    country = xmlGetProp(item, (const xmlChar*)"country");
    countrycode = xmlGetProp(item, (const xmlChar*)"countrycode");
    char * escapedcountrycode = curl_easy_escape(NULL, (char *)countrycode, 0);
    stationcount = xmlGetProp(item, (const xmlChar*)"stationcount");

    url = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)URL_BYSTATE) + 10);
    xmlStrPrintf(url, xmlStrlen((xmlChar*)URL_BYSTATE) + 10, "%s", URL_BYSTATE, escapedname);
    xmlChar buffer[200];
    xmlStrPrintf(buffer,200, "countrycode=%s", (xmlChar*) escapedcountrycode);
    urlAddParameter(&url,buffer);
    xmlStrPrintf(buffer,200, "state=%s", (xmlChar*) escapedname);
    urlAddParameter(&url,buffer);
    urlAddParameter(&url,(xmlChar*)"stateExact=true");

    back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
    xmlStrPrintf(back, xmlStrlen((xmlChar*)mback) + 1, "%s", mback);

    curl_free(escapedname);
    curl_free(escapedcountrycode);

    playable = false;
}

radiobrowserstate::~radiobrowserstate()
{
    if(name != nullptr)
    	xmlFree(name);
    if(country != nullptr)
    	xmlFree(country);
    if(countrycode != nullptr)
    	xmlFree(countrycode);
    if(stationcount != nullptr)
    	xmlFree(stationcount);
    if(back != nullptr)
    	xmlFree(back);
}

int radiobrowserstate::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char[200];
    (*buffer)[0] = 0;

    snprintf(*buffer, 200,  "%s | %s | %s |  %s ", name, country, countrycode, stationcount);
    (*buffer)[199] = 0;
    return strlen(*buffer);

}

const xmlChar * radiobrowserstate::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowserstate::backUrl ()
{
    return back;
}

const xmlChar * radiobrowserstate::order ()
{
    return ordervalue;
}

#define URL_BYCODEC "http://de1.api.radio-browser.info/xml/stations/bycodecexact"
radiobrowsercodec::radiobrowsercodec(xmlDocPtr doc, xmlNodePtr item, const xmlChar * mback)
{
    if((doc == nullptr) || (item == nullptr))
    {
        fprintf(stderr, "nable to create station object. Xml node empty");
        return;
    }
    name = xmlGetProp(item, (const xmlChar*)"name");
    char * escapedname = curl_easy_escape(NULL, (char *)name, 0);
    stationcount = xmlGetProp(item, (const xmlChar*)"stationcount");

    url = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)URL_BYCODEC) + xmlStrlen((xmlChar *)escapedname) + 10);
    xmlStrPrintf(url, xmlStrlen((xmlChar*)URL_BYCODEC) + xmlStrlen(name) + 10, "%s/%s", URL_BYCODEC, escapedname);
    back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
    xmlStrPrintf(back, xmlStrlen((xmlChar*)mback) + 1, "%s", mback);

    curl_free(escapedname);
    playable = false;
}

radiobrowsercodec::~radiobrowsercodec()
{
    if(name != nullptr)
    	xmlFree(name);
    if(stationcount != nullptr)
    	xmlFree(stationcount);
    if(url != nullptr)
    	xmlFree(url);
    if(back != nullptr)
    	xmlFree(back);
}

int radiobrowsercodec::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char[200];
    (*buffer)[0] = 0;

    snprintf(*buffer, 200,  "%s | %s ", name, stationcount);
    (*buffer)[199] = 0;
    return strlen(*buffer);

}

const xmlChar * radiobrowsercodec::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowsercodec::backUrl ()
{
    return back;
}

const xmlChar * radiobrowsercodec::order ()
{
    return ordervalue;
}

#define URL_BYTAG "http://de1.api.radio-browser.info/xml/stations/search"
radiobrowsertag::radiobrowsertag(xmlDocPtr doc, xmlNodePtr item, const xmlChar * mback)
{
    if((doc == nullptr) || (item == nullptr))
    {
        fprintf(stderr, "nable to create station object. Xml node empty");
        return;
    }
    name = xmlGetProp(item, (const xmlChar*)"name");
    char * escapedtag = curl_easy_escape(NULL, (char *)name, 0);
    stationcount = xmlGetProp(item, (const xmlChar*)"stationcount");
    
    url = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)URL_BYTAG) + 10);
    xmlStrPrintf(url, xmlStrlen((xmlChar*)URL_BYTAG) + 10, "%s", URL_BYTAG);
    xmlChar buffer[200];
    xmlStrPrintf(buffer,200, "tag=%s", (xmlChar*) escapedtag);
    urlAddParameter(&url,buffer);
    urlAddParameter(&url,(xmlChar*)"tagExact=true");

    back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
    xmlStrPrintf(back, xmlStrlen((xmlChar*)mback) + 1, "%s", mback);

    playable = false;

    curl_free(escapedtag);
}

radiobrowsertag::~radiobrowsertag()
{
    if(name != nullptr)
    	xmlFree(name);
    if(stationcount != nullptr)
    	xmlFree(stationcount);
    if(url != nullptr)
    	xmlFree(url);
    if(back != nullptr)
    	xmlFree(back);
}

int radiobrowsertag::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char [200];
    (*buffer)[0] = 0;

    snprintf(*buffer, 200,  "%s | %s ", name, stationcount);
    (*buffer)[199] = 0;
    return strlen(*buffer);

}

const xmlChar * radiobrowsertag::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowsertag::backUrl ()
{
    return nullptr;
}

const xmlChar * radiobrowsertag::order ()
{
    return ordervalue;
}

radiobrowsersimple::radiobrowsersimple(const char * mtext, const char * murl, const char *mback)
{
    if(murl != nullptr) {
        url = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)murl) + 1);
        xmlStrPrintf(url, xmlStrlen((xmlChar*)murl) +1, "%s", murl);
    }
    name = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mtext) + 1);
    xmlStrPrintf(name, xmlStrlen((xmlChar*)mtext) +1, "%s", mtext);
    if(mback != nullptr) {
        back = (xmlChar *) xmlMalloc(xmlStrlen((xmlChar*)mback) + 1);
        xmlStrPrintf(back, xmlStrlen((xmlChar*)mback) +1, "%s", mback);
    }

    playable = false;
}

radiobrowsersimple::~radiobrowsersimple()
{
    if(name != nullptr)
    	xmlFree(name);
    if(url != nullptr)
    	xmlFree(url);
}

int radiobrowsersimple::toString (char ** buffer)
{
    if(buffer == nullptr)
        return 0;
    *buffer = new char[xmlStrlen(name) + xmlStrlen(back) + 1];
    (*buffer)[0] = 0;

    snprintf(*buffer, xmlStrlen(name) + xmlStrlen(back) + 1 ,  "%s | %s | %s", name, url, back);
    return strlen(*buffer);

}

const xmlChar * radiobrowsersimple::nextUrl ()
{
    return url;
}

const xmlChar * radiobrowsersimple::backUrl ()
{
    return back;
}

const xmlChar * radiobrowsersimple::order ()
{
    return ordervalue;
}
