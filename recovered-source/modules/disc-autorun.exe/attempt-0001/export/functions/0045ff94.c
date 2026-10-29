/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ff94 FUN_0045ff94
 * Signature and identifiers may be inferred. Body: 0045ff94-004600ad
 * Decompiler message: 
 */

int FUN_0045ff94(int param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  while( true ) {
    if (param_4 <= param_3) {
      return param_3;
    }
    if (param_4 < param_3 * 2) {
      piVar1 = (int *)FUN_0045fb9c(param_2,param_3);
    }
    else {
      piVar1 = (int *)FUN_0045fb70(param_2,param_3);
    }
    if (piVar1 == (int *)0x0) break;
    piVar5 = (int *)(param_3 * 0x20 + param_2);
    piVar5[1] = piVar1[1];
    piVar5[3] = piVar1[3];
    piVar5[5] = piVar1[5];
    *piVar5 = *piVar1;
    piVar5[2] = piVar1[2];
    piVar5[4] = piVar1[4];
    iVar3 = (piVar1[3] - piVar1[2]) * 0xc;
    iVar4 = (piVar1[5] - piVar1[4]) * 0x10;
    iVar2 = 1;
    if (iVar3 < iVar4) {
      iVar2 = 2;
      iVar3 = iVar4;
    }
    if (iVar3 < (piVar1[1] - *piVar1) * 8) {
      iVar2 = 0;
    }
    if (iVar2 == 0) {
      iVar4 = piVar1[1] + *piVar1 >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar1[1] + *piVar1 & 1U) != 0);
      }
      piVar1[1] = iVar4;
      *piVar5 = iVar4 + 1;
    }
    else if (iVar2 == 1) {
      iVar4 = piVar1[3] + piVar1[2] >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar1[3] + piVar1[2] & 1U) != 0);
      }
      piVar1[3] = iVar4;
      piVar5[2] = iVar4 + 1;
    }
    else if (iVar2 == 2) {
      iVar4 = piVar1[5] + piVar1[4] >> 1;
      if (iVar4 < 0) {
        iVar4 = iVar4 + (uint)((piVar1[5] + piVar1[4] & 1U) != 0);
      }
      piVar1[5] = iVar4;
      piVar5[4] = iVar4 + 1;
    }
    FUN_0045fbc4(param_1,piVar1);
    FUN_0045fbc4(param_1,piVar5);
    param_3 = param_3 + 1;
  }
  return param_3;
}

