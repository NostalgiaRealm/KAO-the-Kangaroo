/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ae1 thunk_FUN_00489800
 * Signature and identifiers may be inferred. Body: 00401ae1-00401ae5
 * Decompiler message: 
 */

void thunk_FUN_00489800(float *param_1,undefined4 *param_2)

{
  float *pfVar1;
  int iVar2;
  undefined1 uVar3;
  float fVar4;
  uint uVar5;
  undefined4 *puVar6;
  undefined4 uVar7;
  int iVar8;
  float10 fVar9;
  float10 fVar10;
  float10 fVar11;
  int iStack_678;
  float fStack_670;
  float fStack_66c;
  float fStack_668;
  undefined4 uStack_664;
  undefined4 auStack_660 [408];
  
  pfVar1 = (float *)(param_2 + 9);
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  fStack_670 = *pfVar1 * 5.0;
  fStack_66c = (float)param_2[10] * 5.0;
  fStack_668 = (float)param_2[0xb] * 5.0;
  *param_1 = *param_1 - fStack_670;
  param_1[1] = param_1[1] - fStack_66c;
  param_1[2] = param_1[2] - fStack_668;
  thunk_FUN_00466840(&fStack_670,pfVar1,0x3fff);
  fVar9 = (float10)thunk_FUN_004991f0();
  param_1[1] = 6.0;
  fVar9 = ((float10)8.0 - fVar9 * (float10)16.0) * (float10)4.0;
  fStack_670 = (float)((float10)fStack_670 * fVar9);
  fStack_66c = (float)((float10)fStack_66c * fVar9);
  fStack_668 = (float)((float10)fStack_668 * fVar9);
  *param_1 = fStack_670 + *param_1;
  param_1[2] = fStack_668 + param_1[2];
  fVar9 = (float10)thunk_FUN_004991f0();
  fVar10 = (float10)thunk_FUN_004991f0();
  fVar11 = (float10)thunk_FUN_004991f0();
  param_1[3] = 0.8 - (float)(fVar10 * (float10)1.600000023841858);
  param_1[4] = (float)(fVar9 * (float10)0.6000000238418579) + 0.2;
  param_1[5] = (float)((float10)0.8 - fVar11 * (float10)1.600000023841858);
  param_1[3] = param_1[3] + *pfVar1;
  param_1[4] = param_1[4] + (float)param_2[10];
  param_1[5] = param_1[5] + (float)param_2[0xb];
  if (param_1[4] < 0.1) {
    param_1[4] = 0.1;
  }
  param_1[3] = param_1[3] * 3.0;
  param_1[4] = param_1[4] * 3.0;
  param_1[5] = param_1[5] * 3.0;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  param_1[0x12] = 0.0;
  thunk_FUN_004991f0();
  fVar4 = (float)__ftol();
  param_1[0x13] = fVar4;
  thunk_FUN_004991f0();
  uVar5 = __ftol();
  param_1[0x11] = (float)((uVar5 << 8 | uVar5) << 8 | uVar5);
  if (DAT_005ab2a0 == 0) {
    param_1[0xf] = 8.0;
  }
  else {
    param_1[0xf] = 0.0;
  }
  if ((float)param_2[0xc] == 0.0) {
    param_1[0x11] = (float)&DAT_00603000;
    param_1[0xf] = param_1[0xf] * 1.5;
  }
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar4 = (float)thunk_FUN_00496250(param_2[0x13],DAT_004dc868);
    param_1[0x15] = fVar4;
    *(undefined4 *)((int)fVar4 + 0x34) = 0x80ffffff;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 2;
  }
  if (param_1[0x15] == -NAN) {
    fVar4 = (float)thunk_FUN_00496740(param_2[0x13],DAT_0058cc80,100,0x66);
    param_1[0x15] = fVar4;
    *(undefined1 *)((int)fVar4 + 0x20) = 2;
    *(byte *)((int)param_1[0x15] + 0x21) = *(byte *)((int)param_1[0x15] + 0x21) & 0xfe;
    iVar8 = 0x32;
    puVar6 = auStack_660 + 3;
    do {
      iVar8 = iVar8 + -1;
      puVar6[-3] = *param_2;
      puVar6[-2] = param_2[1];
      puVar6[-1] = param_2[2];
      *puVar6 = 0;
      puVar6 = puVar6 + 4;
    } while (iVar8 != 0);
    thunk_FUN_00496940(param_1[0x15],auStack_660);
    iStack_678 = 0;
    iVar8 = 0;
    do {
      uVar3 = __ftol();
      iVar2 = iStack_678 * 2;
      uVar7 = __ftol();
      uStack_664 = CONCAT31(uStack_664._1_3_,(char)uVar7);
      thunk_FUN_004968c0(param_1[0x15],iVar8,iVar2,uVar3,0xff,iStack_678 * 2 + 2,uVar7,0xff,
                         iVar2 + 1,uVar3,0,1);
      thunk_FUN_004968c0(param_1[0x15],iVar8 + 1,iStack_678 * 2 + 2,uStack_664,0xff,iVar2 + 3,
                         uStack_664,0,iVar2 + 1,uVar3,0,1);
      iVar8 = iVar8 + 2;
      iStack_678 = iStack_678 + 1;
    } while (iVar8 < 100);
  }
  return;
}

