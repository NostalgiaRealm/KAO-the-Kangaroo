/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d88 thunk_FUN_0047a390
 * Signature and identifiers may be inferred. Body: 00402d88-00402d8c
 * Decompiler message: 
 */

void thunk_FUN_0047a390(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float10 fVar5;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [28];
  
  thunk_FUN_004991f0();
  fVar3 = (float)__ftol();
  param_1[0x12] = fVar3;
  param_1[0x10] = 0.0;
  if (param_1[0x15] == -NAN) {
    fVar3 = *(float *)(param_2 + 0x18);
    fVar2 = *(float *)(param_2 + 0xc);
    fVar5 = (float10)thunk_FUN_004991f0();
    *param_1 = (float)(fVar5 * (float10)(fVar3 - fVar2) + (float10)*(float *)(param_2 + 0xc));
    fVar3 = *(float *)(param_2 + 0x20);
    fVar2 = *(float *)(param_2 + 0x14);
    fVar5 = (float10)thunk_FUN_004991f0();
    param_1[2] = (float)(fVar5 * (float10)(fVar3 - fVar2) + (float10)*(float *)(param_2 + 0x14));
    param_1[1] = *(float *)(param_2 + 0x1c);
    fStack_28 = *param_1;
    fStack_24 = param_1[1];
    fStack_20 = param_1[2];
    iVar4 = thunk_FUN_00444d60(&fStack_28,auStack_1c,1,0);
    fVar3 = *(float *)(param_2 + 0x1c);
    if (iVar4 == 0) {
      fVar2 = *(float *)(param_2 + 0x10);
      fVar5 = (float10)thunk_FUN_004991f0();
      fVar5 = (float10)*(float *)(param_2 + 0x1c) - fVar5 * (float10)(fVar3 - fVar2);
    }
    else {
      fVar3 = fVar3 - fStack_24;
      fVar5 = (float10)thunk_FUN_004991f0();
      fVar5 = (float10)*(float *)(param_2 + 0x1c) - fVar5 * (float10)fVar3;
    }
  }
  else {
    fVar5 = (float10)thunk_FUN_004991f0();
    fVar5 = fVar5 * (float10)128.0 + (float10)*(float *)(param_2 + 0x1c);
  }
  param_1[1] = (float)fVar5;
  param_1[4] = -2.625;
  param_1[3] = 0.0;
  param_1[5] = 0.0;
  param_1[3] = param_1[3] * 1.5;
  param_1[4] = param_1[4] * 1.5;
  param_1[5] = param_1[5] * 1.5;
  fVar5 = (float10)thunk_FUN_004991f0();
  param_1[8] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = (float)(fVar5 * (float10)0.0005000000237487257 - (float10)0.002);
  fVar5 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar5 * (float10)4.0 + (float10)5.0);
  fVar3 = *(float *)(param_2 + 0x18);
  fVar2 = *(float *)(param_2 + 0xc);
  fVar5 = (float10)thunk_FUN_004991f0();
  *param_1 = (float)(fVar5 * (float10)(fVar3 - fVar2) + (float10)*(float *)(param_2 + 0xc));
  fVar3 = *(float *)(param_2 + 0x20);
  fVar2 = *(float *)(param_2 + 0x14);
  fVar5 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(fVar5 * (float10)(fVar3 - fVar2) + (float10)*(float *)(param_2 + 0x14));
  fStack_28 = *param_1;
  fStack_24 = param_1[1];
  fStack_20 = param_1[2];
  param_1[0xc] = *param_1;
  param_1[0xd] = param_1[1];
  param_1[0xe] = param_1[2];
  iVar4 = thunk_FUN_00444d60(&fStack_28,auStack_1c,1,0);
  if (iVar4 == 0) {
    param_1[0xd] = *(float *)(param_2 + 0x10);
  }
  else {
    param_1[0xd] = fStack_24;
  }
  iVar4 = param_2 + 0x5c;
  iVar1 = param_2 + 0x50;
  thunk_FUN_00474c50(iVar1,iVar4,param_1);
  thunk_FUN_00474c50(iVar1,iVar4,param_1 + 0xc);
  thunk_FUN_00496c30(*(undefined4 *)(param_2 + 0x4c),iVar1,iVar4);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar3 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cbf8);
    param_1[0x15] = fVar3;
    *(undefined4 *)((int)fVar3 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
    fVar3 = param_1[0xf];
    fVar2 = param_1[0x15];
    *(float *)((int)fVar2 + 0x1c) = fVar3 * 4.0;
    *(float *)((int)fVar2 + 0x20) = fVar3 * 4.0;
  }
  return;
}

