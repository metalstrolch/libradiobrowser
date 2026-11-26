#ifndef __xmlparser_h
#define __xmlparser_h

#include <libxml/parser.h>
#include <libxml/tree.h>
#include "libradiobrowser.h"
#include "getinmemory.h"

int xmlparser_init(void);
int xmlparser_exit(void);
xmlDocPtr xmlparser (struct MemoryStruct * chunk);

#endif
