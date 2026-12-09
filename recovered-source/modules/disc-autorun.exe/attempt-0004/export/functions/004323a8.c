/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004323a8 reviewed_launcher_004323a8
 * Signature and identifiers may be inferred. Body: 004323a8-0043243a
 * Decompiler message: 
 */

void reviewed_launcher_004323a8(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  FUN_0040ede8(0x7fffffff,0x7fffffff,0,param_2,0);
  iVar1 = FUN_0042f2fc(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      iVar2 = FUN_0042f2c0(param_1,iVar3);
      if ((*(char *)(iVar2 + 0x47) != '\0') ||
         (((*(byte *)(iVar2 + 0x20) & 0x10) != 0 && ((*(byte *)(iVar2 + 0x41) & 4) == 0)))) {
        if (*(int *)(iVar2 + 0x30) < *param_2) {
          *param_2 = *(int *)(iVar2 + 0x30);
        }
        if (*(int *)(iVar2 + 0x34) < param_2[1]) {
          param_2[1] = *(int *)(iVar2 + 0x34);
        }
        if (param_2[2] < *(int *)(iVar2 + 0x30) + *(int *)(iVar2 + 0x38)) {
          param_2[2] = *(int *)(iVar2 + 0x30) + *(int *)(iVar2 + 0x38);
        }
        if (param_2[3] < *(int *)(iVar2 + 0x34) + *(int *)(iVar2 + 0x3c)) {
          param_2[3] = *(int *)(iVar2 + 0x34) + *(int *)(iVar2 + 0x3c);
        }
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

