/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c494 FUN_0046c494
 * Signature and identifiers may be inferred. Body: 0046c494-0046c530
 * Decompiler message: 
 */

void FUN_0046c494(short *param_1,int param_2,int param_3,int *param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *local_14;
  int local_10;
  
  iVar4 = *param_1 - param_2;
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  iVar2 = 0;
  for (; iVar4 != 0; iVar4 = iVar4 >> 1) {
    iVar2 = iVar2 + 1;
  }
  piVar1 = (int *)(param_3 + iVar2 * 4);
  *piVar1 = *piVar1 + 1;
  iVar4 = 0;
  local_10 = 1;
  local_14 = &DAT_0047bf9c;
  do {
    iVar2 = (int)param_1[*local_14];
    if (iVar2 == 0) {
      iVar4 = iVar4 + 1;
    }
    else {
      for (; 0xf < iVar4; iVar4 = iVar4 + -0x10) {
        param_4[0xf0] = param_4[0xf0] + 1;
      }
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      iVar3 = 1;
      while (iVar2 = iVar2 >> 1, iVar2 != 0) {
        iVar3 = iVar3 + 1;
      }
      param_4[iVar3 + iVar4 * 0x10] = param_4[iVar3 + iVar4 * 0x10] + 1;
      iVar4 = 0;
    }
    local_10 = local_10 + 1;
    local_14 = local_14 + 1;
  } while (local_10 < 0x40);
  if (0 < iVar4) {
    *param_4 = *param_4 + 1;
  }
  return;
}

