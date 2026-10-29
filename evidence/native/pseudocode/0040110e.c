// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040110e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a3770(undefined4 *param_1,undefined4 *param_2,float *param_3,int param_4,
                       int param_5)

{
  float fVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar2 = param_4;
  fVar1 = SQRT(param_3[2] * param_3[2] + param_3[1] * param_3[1] + *param_3 * *param_3);
  if (fVar1 < (float)_DAT_004c7020) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    return;
  }
  thunk_FUN_004a33c0(&uStack_18,
                     &DAT_005f6410 +
                     (((int)DAT_0061a510 % *(int *)(&DAT_0061a410 + param_4 * 4)) * 0x40 + param_4)
                     * 0x24,&DAT_005f6410 +
                            (((int)(DAT_0061a510 + 1) % *(int *)(&DAT_0061a410 + param_4 * 4)) *
                             0x40 + param_4) * 0x24,DAT_0061a514);
  param_4 = 0;
  uStack_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_c = *param_2;
  uStack_10 = param_2[2];
  uStack_4 = param_2[2];
  uStack_8 = param_2[1];
  if (param_5 == 1) {
    uVar3 = 0x3b23d70a;
  }
  else {
    uVar3 = 0xbb23d70a;
  }
  thunk_FUN_004a3520(&param_4,fVar1,uVar3,iVar2,0x3f800000,&uStack_18,&uStack_c);
  thunk_FUN_004a33c0(param_1,&DAT_005f6410 +
                             ((DAT_0061a510 % *(uint *)(&DAT_0061a410 + iVar2 * 4)) * 0x40 + iVar2)
                             * 0x24,
                     &DAT_005f6410 +
                     (((DAT_0061a510 + 1) % *(uint *)(&DAT_0061a410 + iVar2 * 4)) * 0x40 + iVar2) *
                     0x24,DAT_0061a514);
  return;
}


