/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040269e thunk_FUN_0040f2e0
 * Signature and identifiers may be inferred. Body: 0040269e-004026a2
 * Decompiler message: 
 */

void thunk_FUN_0040f2e0(void)

{
  undefined4 uVar1;
  int iVar2;
  
  if (DAT_004cd5bc != -1) {
    (*DAT_005ccda8)(2,8);
    (*DAT_005ccda8)(1,0);
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(4,1);
    (*DAT_005ccda8)(0x10,1);
    iVar2 = 0;
    if (DAT_004cf1a0 != DAT_00523860 && -1 < DAT_004cf1a0 - DAT_00523860) {
      do {
        uVar1 = __ftol(0x10,0x30,0x30,0xffffffff,DAT_004cd5bc,0,0,0x3f800000,0x3f800000);
        thunk_FUN_004938b0(uVar1);
        iVar2 = iVar2 + 1;
      } while (iVar2 < DAT_004cf1a0 - DAT_00523860);
    }
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}

