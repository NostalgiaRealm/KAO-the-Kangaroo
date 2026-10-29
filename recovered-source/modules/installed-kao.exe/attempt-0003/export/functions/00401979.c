/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401979 reviewed_ilt_target_004981d0
 * Signature and identifiers may be inferred. Body: 00401979-0040197d
 * Decompiler message: 
 */

void reviewed_ilt_target_004981d0(float *param_1,float *param_2)

{
  int iVar1;
  int iVar2;
  float fVar3;
  uint uVar4;
  
  thunk_FUN_0042ec60(s_quat_mat___doesn_t_work__004de994);
  fVar3 = param_2[5] + *param_2 + param_2[10];
  if (0.0 < fVar3) {
    fVar3 = SQRT(fVar3 + 1.0);
    param_1[3] = fVar3 * 0.5;
    fVar3 = 0.5 / fVar3;
    *param_1 = (param_2[6] - param_2[9]) * fVar3;
    param_1[1] = (param_2[8] - param_2[2]) * fVar3;
    param_1[2] = (param_2[1] - param_2[4]) * fVar3;
    return;
  }
  uVar4 = (uint)(*param_2 < param_2[5]);
  if (param_2[uVar4 * 5] < param_2[10]) {
    uVar4 = 2;
  }
  iVar1 = *(int *)(uVar4 * 4 + 0x4de984);
  iVar2 = *(int *)(iVar1 * 4 + 0x4de984);
  fVar3 = SQRT((param_2[uVar4 * 5] - (param_2[iVar2 * 5] + param_2[iVar1 * 5])) + 1.0);
  param_1[uVar4] = fVar3 * 0.5;
  if (fVar3 != 0.0) {
    fVar3 = 0.5 / fVar3;
  }
  param_1[3] = (param_2[iVar2 + iVar1 * 4] - param_2[iVar1 + iVar2 * 4]) * fVar3;
  param_1[iVar1] = (param_2[uVar4 + iVar1 * 4] + param_2[iVar1 + uVar4 * 4]) * fVar3;
  param_1[iVar2] = (param_2[uVar4 + iVar2 * 4] + param_2[iVar2 + uVar4 * 4]) * fVar3;
  return;
}

