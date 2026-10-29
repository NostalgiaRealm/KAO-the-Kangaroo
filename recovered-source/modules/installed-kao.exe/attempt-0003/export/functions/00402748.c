/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402748 thunk_FUN_00451cd0
 * Signature and identifiers may be inferred. Body: 00402748-0040274c
 * Decompiler message: 
 */

void thunk_FUN_00451cd0(void)

{
  int iVar1;
  undefined1 auStack_400 [1024];
  
  if ((DAT_005581a8 != 0) || (DAT_005581a4 != 0)) {
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(0x10,1);
    thunk_FUN_00451800(auStack_400,s__DEMO__004d4e50,&DAT_004d2e18);
    thunk_FUN_00457bf0(auStack_400,0x140,0x20,0x3f333333,0x3f333333,0,0xffffffff,1,0,0);
    thunk_FUN_00451800(auStack_400,s__PressStart__004d4e40,&DAT_004d2e18);
    CallDLL();
    iVar1 = __ftol(1,0,0);
    thunk_FUN_00457bf0(auStack_400,0x140,100,0x3f000000,0x3f000000,0,iVar1 << 0x18 | 0xffffff);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}

