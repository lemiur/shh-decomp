/*
** public domain code by Jerry Coffin, with improvements by HenkJan Wolthuis.
**
** Tested with Visual C 1.0 and Borland C 3.1.
** Compiles without warnings, and seems like it should be pretty
** portable.
*/
/*  
    Modifications by T. Uusitalo:

    +   Hash algorithm replaced by new one (stolen from somewhere, can't remember...)
    +   All names of "global" functions changed 
        to more appropriate
        XMLHTable_<name of method> form + parameter
        order changed to more logical form.
    +   Bug fixed in _Enumerate (see comment in _Enumerate)
    +   got rid of global variables to make code thread safe.
    +   XMLHTable_Destroy uses optional enumeration function
        for freeing user memory
    Still, most CREDITS GO TO COFFIN... ;)
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "xmlhash.h"
#include "xmlcfg.h"

static unsigned char rand8[] = {
     41, 35,190,132,225,108,214,174,
     82,144, 73,241,187,233,235,179,
    166,219, 60,135, 12, 62,153, 36,
     94, 13, 28,  6,183, 71,222, 18,
     77,200, 67,139, 31,  3, 90,125,
      9, 56, 37, 93,212,203,252,150,
    245, 69, 59, 19,137, 10, 50, 32,
    154, 80,238, 64,120, 54,253,246,
    158,220,173, 79, 20,242, 68,102,
    208,107,196, 48,161, 34,145,157,
    218,176,202,  2,185,114, 44,128,
    126,197,213,178,234,201,204, 83,
    191,103, 45,142,131,239, 87, 97,
    255,105,143,205,209, 30,156, 22,
    230, 29,240, 74,119,215,232, 57,
     51,116,244,159,164, 89, 53,207,
    211, 72,117,217, 42,229,192,247,
     43,129, 14, 95,  0,141,123,  5,
     21,  7,130, 24,112,146,100, 84,
    206,177,133,248, 70,106,  4,115,
     47,104,118,250, 17,136,121,254,
    216, 40, 11, 96, 61,151, 39,138,
    194,  8,165,193,140,169,149,155,
    168,167,134,181,231, 85, 78,113,
    226,180,101,122, 99, 38,223,109,
     98,224, 52, 63,227, 65, 15, 27,
    243,160,127,170, 91,184, 58, 16,
     76,236, 49, 66,124,228, 33,147,
    175,111,  1, 23, 86,198,249, 55,
    189,110, 92,195,163,152,199,182,
     81, 25, 46,188,148, 75, 88,210,
    172, 26,162,237,251,221,186,171};

/*
** Hashes a string to produce an unsigned short, which should be
** sufficient for most purposes.
*/

static unsigned hash(char *str, size_t n) 
{
    if (n < 256) {
        unsigned char h = 0;
        while (*str) { h = rand8[h ^ *str]; str++; }
        return h % n;
    } else {
        int h;
        unsigned char h1, h2;

        if (*str == 0) return 0;
        h1 = *str; h2 = *str + 1;
        str++;
        while (*str) {
            h1 = rand8[h1 ^ *str];
            h2 = rand8[h2 ^ *str];
            str++;
        }
        
        /* h is in range 0..65535 */
		h = ((int)h1 << 8)|(int)h2;
        /* use division method to scale */
        return h % n;
	}
}
/* modified 072002 end */

/* Initialize the XMLHTABLE to the size asked for.  Allocates space
** for the correct number of pointers and sets them to NULL.  If it
** can't allocate sufficient memory, signals error by setting the size
** of the table to 0.
*/

LPXMLHTABLE XMLAPI XMLHTable_Create(LPXMLHTABLE table, size_t size) // FUNCTION: SHH 0x10f6d340
{
      size_t i;
      XMLHTABLEBUCKET **temp;

      table -> size  = size;
      table -> table = (XMLHTABLEBUCKET * *)StdMalloc(sizeof(XMLHTABLEBUCKET *) * size);
      temp = table -> table;

      if ( temp == NULL )
      {
            table -> size = 0;
            return table;
      }

      for (i=0;i<size;i++)
            temp[i] = NULL;
      return table;
}

/*
** Insert 'key' into hash table.
** Returns pointer to old data associated with the key, if any, or
** NULL if the key wasn't in the table previously.
*/

void XMLAPI *XMLHTable_Insert(LPXMLHTABLE table, char *key, void *data) // FUNCTION: SHH 0x10f6d3b0
{
      unsigned val = hash(key, table->size);
      XMLHTABLEBUCKET *ptr;

      /*
      ** NULL means this XMLHTABLEBUCKET hasn't been used yet.  We'll simply
      ** allocate space for our new XMLHTABLEBUCKET and put our data there, with
      ** the table pointing at it.
      */

      if (NULL == (table->table)[val])
      {
            (table->table)[val] = (XMLHTABLEBUCKET *)StdMalloc(sizeof(XMLHTABLEBUCKET));
            if (NULL==(table->table)[val])
                  return NULL;

            (table->table)[val] -> key = StdStrDup(key);
            (table->table)[val] -> next = NULL;
            (table->table)[val] -> data = data;
            return (table->table)[val] -> data;
      }

      /*
      ** This spot in the table is already in use.  See if the current string
      ** has already been inserted, and if so, increment its count.
      */

      for (ptr = (table->table)[val];NULL != ptr; ptr = ptr -> next)
            if (0 == strcmp(key, ptr->key))
            {
                  void *old_data;

                  old_data = ptr->data;
                  ptr -> data = data;
                  return old_data;
            }

      /*
      ** This key must not be in the table yet.  We'll add it to the head of
      ** the list at this spot in the hash table.  Speed would be
      ** slightly improved if the list was kept sorted instead.  In this case,
      ** this code would be moved into the loop above, and the insertion would
      ** take place as soon as it was determined that the present key in the
      ** list was larger than this one.
      */

      ptr = (XMLHTABLEBUCKET *)StdMalloc(sizeof(XMLHTABLEBUCKET));
      if (NULL==ptr)
            return NULL;
      ptr -> key = StdStrDup(key);
      ptr -> data = data;
      ptr -> next = (table->table)[val];
      (table->table)[val] = ptr;
      return data;
}

/*
** Look up a key and return the associated data.  Returns NULL if
** the key is not in the table.
*/

void XMLAPI *XMLHTable_Lookup(LPXMLHTABLE table, char *key) // FUNCTION: SHH 0x10f6d630
{
      unsigned val = hash(key, table->size);
      XMLHTABLEBUCKET *ptr;

      if (NULL == (table->table)[val])
            return NULL;

      for ( ptr = (table->table)[val];NULL != ptr; ptr = ptr->next )
      {
            if (0 == strcmp(key, ptr -> key ) )
                  return ptr->data;
      }
      return NULL;
}

/*
** Delete a key from the hash table and return associated
** data, or NULL if not present.
*/

void XMLAPI *XMLHTable_Remove(LPXMLHTABLE table, char *key) // FUNCTION: SHH 0x10f6d6f0
{
      unsigned val = hash(key, table->size);
      void *data;
      XMLHTABLEBUCKET *ptr, *last = NULL;

      if (NULL == (table->table)[val])
            return NULL;

      /*
      ** Traverse the list, keeping track of the previous node in the list.
      ** When we find the node to delete, we set the previous node's next
      ** pointer to point to the node after ourself instead.  We then delete
      ** the key from the present node, and return a pointer to the data it
      ** contains.
      */

      for (last = NULL, ptr = (table->table)[val];
            NULL != ptr;
            last = ptr, ptr = ptr->next)
      {
            if (0 == strcmp(key, ptr -> key))
            {
                  if (last != NULL )
                  {
                        data = ptr -> data;
                        last -> next = ptr -> next;
                        StdFree(ptr->key);
                        StdFree(ptr);
                        return data;
                  }

                  /*
                  ** If 'last' still equals NULL, it means that we need to
                  ** delete the first node in the list. This simply consists
                  ** of putting our own 'next' pointer in the array holding
                  ** the head of the list.  We then dispose of the current
                  ** node as above.
                  */

                  else
                  {
                        data = ptr->data;
                        (table->table)[val] = ptr->next;
                        StdFree(ptr->key);
                        StdFree(ptr);
                        return data;
                  }
            }
      }

      /*
      ** If we get here, it means we didn't find the item in the table.
      ** Signal this by returning NULL.
      */

      return NULL;
}

/*
** free_table iterates the table, calling this repeatedly to free
** each individual node. 
*/

static int free_node(char *key, void *data, void *table)
{
     XMLHTable_Remove((LPXMLHTABLE)table,key);
	 return 0;
}

/*
** Frees the nodes of a table by iterating over it. The second parameter
** is the address of a function similar to function param to _Enumerate
** (with exception of last param being the table itself); when specified,
** the function is responsible for removing the item from the table.
** When FreeTable is set, the bucket array is freed too; the table
** structure itself belongs to the caller.
*/

int XMLAPI XMLHTable_Destroy(LPXMLHTABLE table, int (*func)(char *, void *, void *), int FreeTable) // FUNCTION: SHH 0x10f6d840
{	
	int ret;
	table->userdata = table; /* can use userdata, since it will be trashed anyway... */
	if (!func) 
		ret = XMLHTable_Enumerate(table, free_node);		
	else 
		ret = XMLHTable_Enumerate(table, func);
	table->userdata = NULL;
	if (FreeTable) {
		StdFree(table->table);
		table->table = NULL;
		table->size = 0;
	}
	return ret;
}

/*
** Simply invokes the function given as the second parameter for each
** node in the table, passing it the key and the associated data +
** userdata (can be pointer to destination table if Enumerate is used
** for copying hashtable for example).
*/

int XMLAPI XMLHTable_Enumerate(LPXMLHTABLE table, int (*func)(char *, void *, void *)) // FUNCTION: SHH 0x10f6d8e0
{
      unsigned i, ret;
      XMLHTABLEBUCKET *temp, *next;

      for (i=0;i<table->size; i++)
      {
            if ((table->table)[i] != NULL)
            {
                  for (temp = (table->table)[i];
                        NULL != temp;
                        /*temp = temp -> next 
						bug fix: have to save <temp->next>
						to <next> since it might get destroyed!
						*/
						temp = next)
                  {
						next = temp->next;
                        if ((ret = func(temp->key, (void*)temp->data, table->userdata))) return ret;
                  }
            }
      }
	  return 0;
}

#undef cHT_Ptr

