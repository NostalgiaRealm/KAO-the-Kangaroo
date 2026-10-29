/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00406d70 reviewed_ilt_target_00406d70
 * Signature and identifiers may be inferred. Body: 00406d70-00406e8a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 reviewed_ilt_target_00406d70(void)

{
  DWORD DVar1;
  undefined4 uVar2;
  uint uStack_8;
  undefined1 auStack_4 [4];
  
  if (DAT_005ccf78 == 0) {
    return 1;
  }
  DVar1 = WaitForMultipleObjects(1,(HANDLE *)&DAT_004e4888,0,0xffffffff);
  while (DVar1 != 0xffffffff) {
    if (DAT_004e4c9c == 0) {
      (**(code **)(*DAT_0050bdc8 + 0x10))(DAT_0050bdc8,&uStack_8,auStack_4);
      thunk_FUN_004068b0(DAT_004e4870,&DAT_004e4ca0,20000,0,0x3f800000);
      if (uStack_8 < 0x9c41) {
        uVar2 = 40000;
      }
      else {
        uVar2 = 0;
      }
      thunk_FUN_0049cb60(DAT_0050bdc8,uVar2,&DAT_004e4ca0,40000);
      if (DAT_005ccf7c == 2) {
        thunk_FUN_004068b0(DAT_004e488c,&DAT_004e4ca0,20000,1,0x3f800000);
        if (uStack_8 < 0x9c41) {
          uVar2 = 40000;
        }
        else {
          uVar2 = 0;
        }
        thunk_FUN_0049cb60(DAT_004e4c94,uVar2,&DAT_004e4ca0,40000);
      }
      _DAT_0050bdcc = _DAT_0050bdcc + 1;
    }
    DVar1 = WaitForMultipleObjects(1,(HANDLE *)&DAT_004e4888,0,0xffffffff);
  }
  return 1;
}

