#ifndef __radiobrowserstationitem_h
#define __radiobrowseratationitem_h
#include <libxml/parser.h>
#include <libxml/tree.h>
#include "libradiobrowser.h"

class radiobrowserstation: public radiobrowseritem {
private:
protected:
    xmlChar * stationuuid = nullptr;
    xmlChar * name = nullptr;
    xmlChar * url = nullptr;
    xmlChar * url_resolved = nullptr;
    xmlChar * countrycode = nullptr;
    xmlChar * state = nullptr;
    xmlChar * codec = nullptr;

    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * back = nullptr;
public:
    radiobrowserstation(xmlDocPtr, xmlNodePtr item, const xmlChar * back);
    virtual ~radiobrowserstation();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

class radiobrowserlanguage: public radiobrowseritem {
private:
protected:
    xmlChar * name = nullptr;
    xmlChar * iso_3166_1 = nullptr;
    xmlChar * stationcount = nullptr;

    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * url = nullptr;
    xmlChar * back = nullptr;
public:
    radiobrowserlanguage(xmlDocPtr, xmlNodePtr item, const xmlChar * back);
    virtual ~radiobrowserlanguage();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

class radiobrowserstate: public radiobrowseritem {
private:
protected:
    xmlChar * name = nullptr;
    xmlChar * country = nullptr;
    xmlChar * stationcount = nullptr;

    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * url = nullptr;
    xmlChar * back = nullptr;
public:
    xmlChar * countrycode = nullptr;
    radiobrowserstate(xmlDocPtr, xmlNodePtr item, const xmlChar * back);
    virtual ~radiobrowserstate();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

class radiobrowsercodec: public radiobrowseritem {
private:
protected:
    xmlChar * name = nullptr;
    xmlChar * stationcount = nullptr;

    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * url = nullptr;
    xmlChar * back = nullptr;
public:
    radiobrowsercodec(xmlDocPtr, xmlNodePtr item, const xmlChar * back);
    virtual ~radiobrowsercodec();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

class radiobrowsertag: public radiobrowseritem {
private:
protected:
    xmlChar * name = nullptr;
    xmlChar * stationcount = nullptr;

    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * url = nullptr;
    xmlChar * back = nullptr;
public:
    radiobrowsertag(xmlDocPtr, xmlNodePtr item, const xmlChar * back);
    virtual ~radiobrowsertag();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

class radiobrowsersimple: public radiobrowseritem {
private:
protected:
    xmlChar * name = nullptr;
    xmlChar * url = nullptr;
    xmlChar * ordervalue = (xmlChar*) "name";
    xmlChar * back = nullptr;
public:
    radiobrowsersimple(const char * text, const char * url, const char * back);
    virtual ~radiobrowsersimple();
    virtual int toString (char ** buffer);
    virtual const xmlChar * nextUrl ();
    virtual const xmlChar * backUrl ();
    virtual const xmlChar * order ();
};

#endif
