#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libradiobrowser.h"


int main (int argc, char ** argv) {
    list <radiobrowseritem *> * itemlist = NULL;
    radiobrowser browser;

    itemlist = browser.browse (NULL, 1, 10, NULL);

    if(itemlist != NULL) {
        list <radiobrowseritem *> :: iterator it;
        for ( it=itemlist->begin() ; it != itemlist->end(); it++ ) {
            char * buffer = NULL;
            (*it)->toString(&buffer);
            if(buffer != NULL) {
                printf("%s\n", buffer);
                delete [] buffer;
            }
        }
        it=itemlist->begin();
        list <radiobrowseritem *> * children = browser.browse(*(it), 1, 11, NULL);
	if(children != nullptr)
	{
            for ( it=children->begin() ; it != children->end(); it++ ) {
                char * buffer = NULL;
                (*it)->toString(&buffer);
                if(buffer != NULL) {
                    printf("%s\n", buffer);
                    delete [] buffer;
                }
            }
            radiobrowser::delete_itemlist (children);
	}
        radiobrowser::delete_itemlist (itemlist);
    }
    return 0;
}
