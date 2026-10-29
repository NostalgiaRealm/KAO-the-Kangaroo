/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043cef0 reviewed_launcher_0043cef0
 * Signature and identifiers may be inferred. Body: 0043cef0-0043cfd5
 * Decompiler message: 
 */

void reviewed_launcher_0043cef0(int *param_1,int param_2,char param_3)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = (int *)FUN_0043c930((int)param_1);
  uVar2 = FUN_00402fbc(piVar1,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar2 != '\0') {
    if ((param_3 == '\0') || (param_1[9] == 0)) {
      FUN_0043c7b0(param_1,*(uint **)(param_2 + 0x54));
    }
    if ((param_3 == '\0') || ((char)param_1[0xb] == '\0')) {
      FUN_0043c820((int)param_1,*(byte *)(param_2 + 0x58));
    }
    if ((param_3 == '\0') || (*(char *)((int)param_1 + 0x2d) == '\x01')) {
      FUN_0043c874(param_1,*(byte *)(param_2 + 0x59));
    }
    if ((param_3 == '\0') || (param_1[0x12] == 0)) {
      param_1[0x12] = *(int *)(param_2 + 0x5c);
    }
    if ((param_3 == '\0') || (param_1[0x13] == 0)) {
      FUN_00403b3c(param_1 + 0x13,*(undefined4 **)(param_2 + 0x60));
    }
    if ((param_3 == '\0') || (param_1[0xd] == -1)) {
      FUN_0043c9a0(param_1,*(int *)(param_2 + 100));
    }
    if ((param_3 == '\0') || ((short)param_1[0x15] == 0)) {
      FUN_0043c97c(param_1,*(short *)(param_2 + 0x68));
    }
    if ((param_3 == '\0') || (*(char *)((int)param_1 + 0x32) == '\x01')) {
      FUN_0043c990(param_1,*(char *)(param_2 + 0x6a));
    }
    if ((param_3 == '\0') || (*(short *)((int)param_1 + 0x82) == 0)) {
      param_1[0x20] = *(int *)(param_2 + 0x30);
      param_1[0x21] = *(int *)(param_2 + 0x34);
    }
  }
  return;
}

