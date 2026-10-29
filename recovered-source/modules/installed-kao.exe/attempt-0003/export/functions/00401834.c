/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401834 thunk_FUN_004796a0
 * Signature and identifiers may be inferred. Body: 00401834-00401838
 * Decompiler message: 
 */

void thunk_FUN_004796a0(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  int iVar5;
  float fVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  float10 fVar10;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [28];
  
  param_1[0x12] = 0.0;
  fVar6 = *(float *)(param_2 + 0x18);
  fVar2 = *(float *)(param_2 + 0xc);
  fVar10 = (float10)thunk_FUN_004991f0();
  fVar3 = *(float *)(param_2 + 0xc);
  param_1[1] = 0.0;
  *param_1 = (float)(fVar10 * (float10)(fVar6 - fVar2) + (float10)fVar3);
  fVar6 = *(float *)(param_2 + 0x20);
  fVar2 = *(float *)(param_2 + 0x14);
  fVar10 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(fVar10 * (float10)(fVar6 - fVar2) + (float10)*(float *)(param_2 + 0x14));
  if (param_1[0x15] == -NAN) {
    fVar6 = *(float *)(param_2 + 0x1c);
    fVar2 = *(float *)(param_2 + 0x10);
    fVar10 = (float10)thunk_FUN_004991f0();
    fVar10 = fVar10 * (float10)(fVar6 - fVar2) + (float10)*(float *)(param_2 + 0x10);
  }
  else {
    if (*(int *)(param_2 + 0x48) == 1) {
      param_1[1] = *(float *)(param_2 + 0x1c);
      goto LAB_0047972b;
    }
    fVar10 = (float10)thunk_FUN_004991f0();
    fVar10 = fVar10 * (float10)128.0 + (float10)*(float *)(param_2 + 0x1c);
  }
  param_1[1] = (float)fVar10;
LAB_0047972b:
  param_1[9] = *param_1;
  param_1[10] = param_1[1];
  param_1[0xb] = param_1[2];
  fVar10 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)(fVar10 * (float10)0.4000000059604645);
  fVar10 = (float10)thunk_FUN_004991f0();
  param_1[5] = 0.0;
  param_1[6] = 0.0;
  param_1[4] = (float)(fVar10 * (float10)4.0 - (float10)8.0);
  fVar10 = (float10)thunk_FUN_004991f0();
  fStack_28 = *param_1;
  fStack_24 = param_1[1];
  param_1[8] = 0.0;
  fStack_20 = param_1[2];
  param_1[0xc] = *param_1;
  param_1[0xd] = param_1[1];
  param_1[7] = (float)((fVar10 * (float10)0.004999999888241291 - (float10)0.02) * (float10)4.0);
  param_1[0xe] = param_1[2];
  iVar5 = thunk_FUN_00444d60(&fStack_28,auStack_1c,1,0);
  if (iVar5 == 0) {
    fVar6 = *(float *)(param_2 + 0x10);
    param_1[0x17] = 1.4013e-45;
    param_1[0xd] = fVar6;
  }
  else {
    param_1[0x17] = 0.0;
    param_1[0xd] = fStack_24;
  }
  iVar5 = param_2 + 0x5c;
  iVar1 = param_2 + 0x50;
  thunk_FUN_00474c50(iVar1,iVar5,param_1);
  thunk_FUN_00474c50(iVar1,iVar5,param_1 + 0xc);
  thunk_FUN_00496c30(*(undefined4 *)(param_2 + 0x4c),iVar1,iVar5);
  if (param_1[0x15] == -NAN) {
    fVar6 = (float)thunk_FUN_00496020(*(undefined4 *)(param_2 + 0x4c));
    param_1[0x15] = fVar6;
    param_1[0x16] = 0.0;
    *(undefined1 *)((int)fVar6 + 0x20) = 2;
    uVar4 = *(uint *)(param_2 + 0x44);
    uVar7 = __ftol();
    uVar8 = __ftol();
    uVar9 = __ftol();
    fVar6 = param_1[0x15];
    *(uint *)((int)fVar6 + 0x18) = uVar4 | 0x80000000;
    *(uint *)((int)fVar6 + 0x1c) = ((uVar7 | 0xffff8000) << 8 | uVar8) << 8 | uVar9;
  }
  return;
}

