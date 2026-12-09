/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d5c8 reviewed_launcher_0044d5c8
 * Signature and identifiers may be inferred. Body: 0044d5c8-0044d62c;0044d646-0044d655
 * Decompiler message: 
 */

void reviewed_launcher_0044d5c8(int *param_1,int param_2)

{
  char cVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = &stack0xfffffffc;
  if ((char)param_1[0x80] == '\0') {
    *(undefined1 *)(param_1 + 0x80) = 1;
    puStack_1c = &LAB_0044d62d;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    if ((*(short *)(param_2 + 6) == 0) || (*(short *)(param_2 + 6) == 5)) {
      cVar1 = (**(code **)(*(int *)param_1[9] + 0xb8))();
      if (cVar1 != '\0') {
        FUN_00427374(param_1,param_2,extraout_ECX);
      }
    }
    *in_FS_OFFSET = uStack_20;
    *(undefined1 *)(param_1 + 0x80) = 0;
  }
  return;
}

