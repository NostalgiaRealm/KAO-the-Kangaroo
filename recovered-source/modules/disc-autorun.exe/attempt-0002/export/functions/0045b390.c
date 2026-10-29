/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045b390 FUN_0045b390
 * Signature and identifiers may be inferred. Body: 0045b390-0045b43d
 * Decompiler message: 
 */

void FUN_0045b390(undefined4 param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_10;
  
  iVar1 = param_2[2];
  local_10 = param_2[6] * iVar1 * 0x80;
  iVar4 = 0;
  while( true ) {
    if (param_2[4] <= iVar4) {
      return;
    }
    if (param_2[5] < param_2[4] - iVar4) {
      iVar2 = param_2[5];
    }
    else {
      iVar2 = param_2[4] - iVar4;
    }
    iVar3 = param_2[6] + iVar4;
    if (param_2[7] - iVar3 <= iVar2) {
      iVar2 = param_2[7] - iVar3;
    }
    if (param_2[1] - iVar3 <= iVar2) {
      iVar2 = param_2[1] - iVar3;
    }
    if (iVar2 < 1) break;
    iVar2 = iVar2 * iVar1 * 0x80;
    if (param_3 == 0) {
      (*(code *)param_2[0xc])
                (param_1,param_2 + 0xc,*(undefined4 *)(*param_2 + iVar4 * 4),iVar2,local_10);
    }
    else {
      (*(code *)param_2[0xd])
                (param_1,param_2 + 0xc,*(undefined4 *)(*param_2 + iVar4 * 4),iVar2,local_10);
    }
    local_10 = local_10 + iVar2;
    iVar4 = iVar4 + param_2[5];
  }
  return;
}

