#ifndef __libradiobrowser_h
#define __libradiobrowser_h

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <list>
using std::list;

class radiobrowseritem {
public:
    virtual ~radiobrowseritem() = 0;
    virtual int toString (char ** buffer) = 0;
    virtual const xmlChar * nextUrl () = 0;
    virtual const xmlChar * backUrl () = 0;
    virtual const xmlChar * order () = 0;
    bool playable = false;
};

class radiobrowser {
    public:
        radiobrowser();
        ~radiobrowser();
        list <radiobrowseritem *> * browse (radiobrowseritem * base, int startitem, int enditem, int *count);

        static void delete_itemlist (list <radiobrowseritem*> * items);
};

#endif
