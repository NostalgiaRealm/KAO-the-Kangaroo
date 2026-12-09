/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b4154 _setbuf
 * Signature and identifiers may be inferred. Body: 004b4154-004b4178
 * Decompiler message: 
 */

/* Library Function - Single Match
    _setbuf
   
   Libraries: Visual Studio 2003 Release, Visual Studio 2005 Release */

void __cdecl _setbuf(FILE *_File,char *_Buffer)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (_Buffer == (char *)0x0) {
    uVar2 = 0;
    uVar1 = 4;
    _Buffer = (char *)0x0;
  }
  else {
    uVar2 = 0x200;
    uVar1 = 0;
  }
  FUN_004b95cd(_File,_Buffer,uVar1,uVar2);
  return;
}

