
/* vim: set et ts=3 sw=3 sts=3 ft=c:
 *
 * Copyright (C) 2012-2027 the json-parser authors  All rights reserved.
 * https://github.com/json-parser/json-parser
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *   notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#ifndef JSON_PARSER_JSON_H
#define JSON_PARSER_JSON_H

#ifndef JSON_NO_DEPRECATED
   /* compatiblity with v1.1.1 and older, to be removed in v2.0.0 */
   #define _JSON_H
   #define _json_value json_value
   #define _json_object_entry json_object_entry
#endif

#ifndef json_char
   #define json_char char
#endif

#ifndef json_int_t
   #undef JSON_INT_T_OVERRIDDEN
   #if defined(_MSC_VER)
      #define json_int_t __int64
   #elif (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) || (defined(__cplusplus) && __cplusplus >= 201103L)
      /* C99 and C++11 */
      #include <stdint.h>
      #define json_int_t int_fast64_t
   #else
      /* C89 */
      #define json_int_t long
   #endif
#else
   #define JSON_INT_T_OVERRIDDEN 1
#endif

#include <stddef.h>

#ifdef __cplusplus

   #ifndef JSON_NO_DEPRECATED
      #include <string.h>
   #endif

   /* for the C++ operator sugar only, do not rely on */
   template <typename T = json_char>
   struct json_char_helper
   {
      static const json_char empty [1];
   };
   template <typename T>
   const json_char json_char_helper <T>::empty [1] = { T() };

   extern "C"
   {

#endif

#ifndef JSON_NOEXCEPT
   #if defined(__cplusplus) && (__cplusplus >= 201103L || (defined(_MSC_VER) && _MSVC_LANG >= 201103L))
      #define JSON_NOEXCEPT noexcept
   #else
      #define JSON_NOEXCEPT
   #endif
#endif

#ifndef JSON_NOEXCEPT_USER
   #if defined(JSON_NO_DEPRECATED) && defined(__cplusplus) && (__cplusplus >= 201103L || (defined(_MSC_VER) && _MSVC_LANG >= 201103L))
      #define JSON_NOEXCEPT_USER noexcept
   #else
      #define JSON_NOEXCEPT_USER
   #endif
#endif

#ifndef JSON_EXPORT
   #define JSON_EXPORT
#endif

typedef struct json_settings
{
   unsigned long max_memory;  /* should be size_t, but would modify the API */
   int settings;

   /* Custom allocator support (leave null to use malloc/free)
    * C++: implementations must be nothrow and marked noexcept if possible.
    */

   void * (* mem_alloc) (size_t, int zero, void * user_data) JSON_NOEXCEPT_USER;
   void (* mem_free) (void *, void * user_data) JSON_NOEXCEPT_USER;

   void * user_data;  /* will be passed to mem_alloc and mem_free */

   size_t value_extra;  /* how much extra space to allocate for values? */

} json_settings;

#define json_enable_comments  0x01
#define json_enable_linting   0x02

typedef enum json_type
{
   json_none, /* only used by the C++ operator sugar */
   json_object,
   json_array,
   json_integer,
   json_double,
   json_string,
   json_boolean,
   json_null

} json_type;

JSON_EXPORT
extern const struct json_value json_value_none;

typedef struct json_string_span
{
   unsigned int length;
   json_char * ptr; /* null terminated, embedded nulls supported */

} json_string_span;

typedef struct json_object_entry
{
    json_char * name; /* null terminated, embedded nulls supported */
    unsigned int name_length;

    struct json_value * value;

} json_object_entry;

typedef struct json_object_entry_span
{
   unsigned int length; /* if 0, values == NULL */
   json_object_entry * values;

   #if defined(__cplusplus)
   json_object_entry * begin () const JSON_NOEXCEPT
   {  return values;
   }
   json_object_entry * end () const JSON_NOEXCEPT
   {  return values + length;
   }
   #endif

} json_object_entry_span;

typedef struct json_array_entry_span
{
   unsigned int length; /* if 0, values == NULL */
   struct json_value ** values; /* elements never null (values[n] != NULL) */

   #if defined(__cplusplus)
   json_value ** begin () const JSON_NOEXCEPT
   {  return values;
   }
   json_value ** end () const JSON_NOEXCEPT
   {  return values + length;
   }
   #endif

} json_array_entry_span;

typedef union json_type_union
{
   int boolean;
   json_int_t integer;
   double dbl;
   json_string_span string;
   json_object_entry_span object;
   json_array_entry_span array;

} json_type_union;

typedef struct json_value
{
   struct json_value * parent;

   json_type type;
   json_type_union u;

   union
   {
      struct json_value * next_alloc;
      void * object_mem;

   } _reserved;

   #ifdef JSON_TRACK_SOURCE

      /* Location of the value in the source JSON
       */
      unsigned int line, col;

   #endif


   /* Some C++ operator sugar */

   #ifdef __cplusplus

      #ifndef JSON_NO_DEPRECATED
         /* compatiblity with v1.1.1 and older, to be removed in v2.0.0 */
         json_value () JSON_NOEXCEPT
         {  memset (this, 0, sizeof (json_value));
         }
      #endif

         const struct json_value &operator [] (int index) const JSON_NOEXCEPT
         {
            if (type != json_array || index < 0
                     || (static_cast <unsigned int> (index) ) >= u.array.length)
            {
               return json_value_none;
            }

            return *u.array.values [index];
         }
         json_array_entry_span view_array() const JSON_NOEXCEPT
         {
            if (type != json_array)
            {  json_array_entry_span ret = {};
               return ret;
            }

            return u.array;
         }

         const struct json_value &operator [] (const json_char * index) const JSON_NOEXCEPT
         {
            if (type != json_object)
               return json_value_none;

            unsigned int index_length = 0;
            while (index [index_length])
               if (++ index_length < 1)
                  return json_value_none;

            for (unsigned int i = 0; i < u.object.length; ++ i)
            {
               if (u.object.values [i].name_length != index_length)
                  continue;
               bool match = true;
               for (unsigned int j = 0; j < u.object.values [i].name_length; ++ j)
               {
                  if (index [j] != u.object.values [i].name [j])
                  {  match = false;
                     break;
                  }
               }
               if (match)
                  return *u.object.values [i].value;
            }

            return json_value_none;
         }
         json_object_entry_span view_object() const JSON_NOEXCEPT
         {
            if (type != json_object)
            {  json_object_entry_span ret = {};
               return ret;
            }

            return u.object;
         }

         operator const json_char * () const JSON_NOEXCEPT
         {  return (type == json_string) ? u.string.ptr : json_char_helper <>::empty;
         }

         operator json_int_t () const JSON_NOEXCEPT
         {
            if (type == json_integer)
               return u.integer;
            else if (type == json_double)
               return static_cast <json_int_t> (u.dbl);

            return 0;
         }

         operator bool () const JSON_NOEXCEPT
         {
            if (type != json_boolean)
               return false;

            return u.boolean != 0;
         }

         operator double () const JSON_NOEXCEPT
         {
            if (type == json_double)
               return u.dbl;
            else if (type == json_integer)
               return static_cast <double> (u.integer);

            return 0;
         }

   #endif

} json_value;

JSON_EXPORT
json_value * json_parse (const json_char * json,
                         size_t length) JSON_NOEXCEPT;

#define json_error_max 128
JSON_EXPORT
json_value * json_parse_ex (const json_settings *,
                            const json_char * json,
                            size_t length,
                            char * error) JSON_NOEXCEPT;

JSON_EXPORT
void json_value_free (json_value *) JSON_NOEXCEPT;


/* Not usually necessary, unless you used a custom mem_alloc and now want to
 * use a custom mem_free.
 */
JSON_EXPORT
void json_value_free_ex (const json_settings *,
                         json_value *) JSON_NOEXCEPT;


#ifdef __cplusplus
   } /* extern "C" */
#endif

#endif
