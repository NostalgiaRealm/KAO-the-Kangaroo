/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040199c thunk_FUN_00452190
 * Signature and identifiers may be inferred. Body: 0040199c-004019a0
 * Decompiler message: 
 */

void thunk_FUN_00452190(void)

{
  undefined4 uVar1;
  undefined1 auStack_400 [1024];
  
  if (DAT_00557d44 == 0) {
    DAT_00578d54 = 1;
    DAT_00578d4c = 1;
    (*DAT_005ccda8)(5,2);
    (*DAT_005ccda8)(0x10,1);
    if (DAT_00578d4c != 0) {
      uVar1 = thunk_FUN_00451800(auStack_400,s__UnEnergy__004d4efc,&DAT_004d2de0,0x244,0x44,
                                 0x3e800000,0x3e800000,0,0xffffffff,1,0,6);
      thunk_FUN_00457bf0(uVar1);
    }
    if (DAT_00578d50 != 0) {
      uVar1 = thunk_FUN_00451800(auStack_400,s__UnGloves__004d4eec,&DAT_004d2de0,0x244,0x6c,
                                 0x3e800000,0x3e800000,0,0xffffffff,1,0,6);
      thunk_FUN_00457bf0(uVar1);
    }
    if (DAT_00578d54 != 0) {
      uVar1 = thunk_FUN_00451800(auStack_400,s__UnLives__004d4ee0,&DAT_004d2de0,0x244,0x94,
                                 0x3e800000,0x3e800000,0,0xffffffff,1,0,6);
      thunk_FUN_00457bf0(uVar1);
    }
    if (DAT_00578d58 != 0) {
      uVar1 = thunk_FUN_00451800(auStack_400,s__UnChkpnts__004d4ed0,&DAT_004d2de0,0x244,0xbc,
                                 0x3e800000,0x3e800000,0,0xffffffff,1,0,6);
      thunk_FUN_00457bf0(uVar1);
    }
    (*DAT_005ccda8)(5,0);
    (*DAT_005ccda8)(0x10,0);
  }
  return;
}

