/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467854 FUN_00467854
 * Signature and identifiers may be inferred. Body: 00467854-004678f4
 * Decompiler message: 
 */

void FUN_00467854(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  if (param_1[0x2b] == 0) {
    piVar3 = (int *)((int)param_1 + 0xed);
    for (iVar2 = 0; iVar2 < *(int *)((int)param_1 + 0xe9); iVar2 = iVar2 + 1) {
      iVar1 = *piVar3;
      if (*(int *)((int)param_1 + 0xd9) == 0) {
        FUN_00467334(param_1,*(int *)(iVar1 + 0x14),0);
        FUN_00467334(param_1,*(int *)(iVar1 + 0x18),1);
      }
      else if (*(int *)((int)param_1 + 0x131) == 0) {
        if (*(int *)((int)param_1 + 0x139) == 0) {
          FUN_00467334(param_1,*(int *)(iVar1 + 0x14),0);
        }
      }
      else {
        FUN_00467334(param_1,*(int *)(iVar1 + 0x18),1);
      }
      piVar3 = piVar3 + 1;
    }
  }
  else {
    FUN_00467410();
  }
  if (param_1[0x30] != 0) {
    FUN_00467414(param_1);
  }
  FUN_004674e4(param_1);
  return;
}

