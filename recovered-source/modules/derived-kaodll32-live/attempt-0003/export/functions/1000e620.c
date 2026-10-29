/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000e620 __cfltcvt
 * Signature and identifiers may be inferred. Body: 1000e620-1000e684
 * Decompiler message: 
 */

/* Library Function - Single Match
    __cfltcvt
   
   Library: Visual Studio 1998 Release */

errno_t __cdecl
__cfltcvt(double *arg,char *buffer,size_t sizeInBytes,int format,int precision,int caps)

{
  errno_t eVar1;
  int unaff_retaddr;
  
  if ((sizeInBytes != 0x65) && (sizeInBytes != 0x45)) {
    if (sizeInBytes == 0x66) {
      eVar1 = __cftof(arg,buffer,format,unaff_retaddr);
      return eVar1;
    }
    eVar1 = FUN_1000e510(arg,buffer,format,precision);
    return eVar1;
  }
  eVar1 = __cftoe(arg,buffer,format,precision,unaff_retaddr);
  return eVar1;
}

