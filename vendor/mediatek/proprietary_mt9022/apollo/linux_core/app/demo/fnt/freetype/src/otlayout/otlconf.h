/*----------------------------------------------------------------------------
 * No Warranty :  Except  as  may  be  otherwise  agreed  to  in  writing, no *
 * warranties  of  any  kind,  whether  express or  implied, are given by MTK *
 * with  respect  to  any  Confidential  Information  or any use thereof, and *
 * the  Confidential  Information  is  provided  on  an  "AS IS"  basis.  MTK *
 * hereby  expressly  disclaims  all  such  warranties, including any implied *
 * warranties   of  merchantability ,  non-infringement  and  fitness  for  a *
 * particular purpose and any warranties arising out of course of performance *
 * course  of dealing or usage of trade.  Parties further acknowledge that in *
 * connection  with  the Purpose, Company may, either presently and/or in the *
 * future,   instruct   MTK   to   assist  it  in  the  development  and  the *
 * implementation,  in accordance with Company's designs, of certain software *
 * relating  to  Company's  product(s)  (the  "Services").   Except as may be *
 * otherwise agreed to in writing, no warranties of any kind, whether express *
 * or  implied,  are  given by MTK with respect to the Services provided, and *
 * the  Services  are  provided  on  an  "AS  IS"  basis.   Company   further *
 * acknowledges  that  the  Services  may  contain  errors,  which testing is *
 * important  and  it  is  solely  responsible for fully testing the Services *
 * and/or   derivatives   thereof   before  they  are  used,  sublicensed  or *
 * distributed.   Should  there  be any third party action brought again MTK, *
 * arising  out  of  or  relating  to  the  Services,  Company agree to fully *
 * indemnify and hold MTK harmless.                                           *
 *---------------------------------------------------------------------------*/
#ifndef __OT_LAYOUT_CONFIG_H__
#define __OT_LAYOUT_CONFIG_H__

 /************************************************************************/
 /************************************************************************/
 /*****                                                              *****/
 /*****                    CONFIGURATION MACROS                      *****/
 /*****                                                              *****/
 /************************************************************************/
 /************************************************************************/

#ifdef __cplusplus
#  define OTL_BEGIN_HEADER  extern "C" {
#else
#  define OTL_BEGIN_HEADER  /* nothing */
#endif

#ifdef __cplusplus
#  define OTL_END_HEADER   }
#else
#  define OTL_END_HEADER   /* nothing */
#endif

#ifndef OTL_API
#  ifdef __cplusplus
#    define  OTL_API( x )   extern "C"
#  else
#    define  OTL_API( x )   extern x
#  endif
#endif

#ifndef OTL_APIDEF
#  define  OTL_APIDEF( x )  x
#endif

#ifndef OTL_LOCAL
#  define OTL_LOCAL( x )   extern x
#endif

#ifndef OTL_LOCALDEF
#  define OTL_LOCALDEF( x )  x
#endif

#define  OTL_BEGIN_STMNT  do {
#define  OTL_END_STMNT    } while (0)
#define  OTL_DUMMY_STMNT  OTL_BEGIN_STMNT OTL_END_STMNT

#define  OTL_UNUSED( x )       (x)=(x)
#define  OTL_UNUSED_CONST(x)   (void)(x)


#include <limits.h>
#if UINT_MAX == 0xFFFFU
#  define OTL_SIZEOF_INT  2
#elif UINT_MAX == 0xFFFFFFFFU
#  define OTL_SIZEOF_INT  4
#elif UINT_MAX > 0xFFFFFFFFU && UINT_MAX == 0xFFFFFFFFFFFFFFFFU
#  define OTL_SIZEOF_INT  8
#else
#  error  "unsupported number of bytes in 'int' type!"
#endif

#if ULONG_MAX == 0xFFFFFFFFU
#  define  OTL_SIZEOF_LONG  4
#elif ULONG_MAX > 0xFFFFFFFFU && ULONG_MAX == 0xFFFFFFFFFFFFFFFFU
#  define  OTL_SIZEOF_LONG  8
#else
#  error  "unsupported number of bytes in 'long' type!"
#endif

#include <setjmp.h>
#define  OTL_jmp_buf   jmp_buf
#define  otl_setjmp    setjmp
#define  otl_longjmp   longjmp

/* */

#endif /* __OT_LAYOUT_CONFIG_H__ */
