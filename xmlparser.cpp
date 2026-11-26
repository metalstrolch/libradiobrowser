/**
 * section: Parsing
 * synopsis: Parse an XML document in memory to a tree and free it
 * purpose: Demonstrate the use of xmlReadMemory() to read an XML file
 *          into a tree and and xmlFreeDoc() to free the resulting tree
 * usage: parse3
 * test: parse3
 * author: Daniel Veillard
 * copy: see Copyright for the status of this software.
 */

#include <stdio.h>
#include <stdlib.h>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <errno.h>
#include "xmlparser.h"


int xmlparser_init(void) {
    /*
     * this initialize the library and check potential ABI mismatches
     * between the version it was compiled for and the actual shared
     * library used.
     */
    LIBXML_TEST_VERSION
    return 0;
}

int xmlparser_exit(void) {
    /*
     * Cleanup function for the XML library.
     */
    xmlCleanupParser();
    /*
     * this is to debug memory for regression tests
     */
    //xmlMemoryDump();
    return 0;
}

xmlDocPtr xmlparser (struct MemoryStruct * chunk) {
    xmlDocPtr doc = NULL;

    /*
     * The document being in memory, it have no base per RFC 2396,
     *      * and the "noname.xml" argument will serve as its base.
     *           */
    doc = xmlReadMemory(chunk->memory, chunk->size, "noname.xml", NULL, XML_PARSE_NOBLANKS);
    if (doc == NULL) {
        fprintf(stderr, "Failed to parse document\n");
    }
    return doc;
}

