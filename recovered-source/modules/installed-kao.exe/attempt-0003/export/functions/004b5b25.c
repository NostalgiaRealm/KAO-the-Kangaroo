/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b5b25 __cfltcvt
 * Signature and identifiers may be inferred. Body: 004b5b25-004b5b75
 * Decompiler message: 
 */

/* Library Function - Single Match
    __cfltcvt
   
   Library: Visual Studio 2003 Release */

errno_t __cdecl
__cfltcvt(double *arg,char *buffer,size_t sizeInBytes,int format,int precision,int caps)

{
  errno_t eVar1;
  
  if ((sizeInBytes == 0x65) || (sizeInBytes == 0x45)) {
    eVar1 = FUN_004b585e(arg,buffer,format,precision);
  }
  else {
    if (sizeInBytes == 0x66) {
      eVar1 = FUN_004b5962(arg,buffer,format);
      return eVar1;
    }
    eVar1 = FUN_004b5a40(arg,buffer,format,precision);
  }
  return eVar1;
}

