/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d2e0 FUN_0044d2e0
 * Signature and identifiers may be inferred. Body: 0044d2e0-0044d35e
 * Decompiler message: 
 */

void FUN_0044d2e0(int param_1)

{
  UINT_PTR UVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0044d35f;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  KillTimer(*(HWND *)(param_1 + 0x28),1);
  if (((*(UINT *)(param_1 + 0x24) != 0) && (*(char *)(param_1 + 0x38) != '\0')) &&
     (*(short *)(param_1 + 0x32) != 0)) {
    UVar1 = SetTimer(*(HWND *)(param_1 + 0x28),1,*(UINT *)(param_1 + 0x24),(TIMERPROC)0x0);
    if (UVar1 == 0) {
      FUN_0040545c((undefined4 *)PTR_PTR_0047cdc0,(int *)&local_8);
      piVar2 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',local_8);
      FUN_0040359c(piVar2);
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0044d366;
  puStack_18 = (undefined1 *)0x44d35e;
  FUN_00403ae8((int *)&local_8);
  return;
}

