// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401357

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004106c0(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  
  fVar3 = (float10)((ushort)-*(short *)(param_2 + 6) >> 1) * (float10)_DAT_004c73a8;
  fVar4 = (float10)fcos(fVar3);
  fVar5 = (float10)(*(ushort *)(param_2 + 4) >> 1) * (float10)_DAT_004c73a8;
  fVar6 = (float10)fcos(fVar5);
  fVar1 = (float)fVar6;
  fVar6 = (float10)((ushort)-*(short *)(param_2 + 2) >> 1) * (float10)_DAT_004c73a8;
  fVar7 = (float10)fcos(fVar6);
  fVar3 = (float10)fsin(fVar3);
  fVar5 = (float10)fsin((float10)(float)fVar5);
  fVar6 = (float10)fsin((float10)(float)fVar6);
  fVar8 = (float10)(float)fVar7 * (float10)(float)fVar4;
  fVar4 = (float10)(float)fVar6 * (float10)(float)fVar4;
  fVar7 = (float10)(float)fVar3 * (float10)(float)fVar7;
  fVar2 = (float)fVar6 * (float)fVar3;
  param_1[2] = (float)((float10)fVar1 * fVar7 - fVar5 * fVar4);
  param_1[1] = (float)-(fVar5 * fVar8 + (float10)fVar1 * (float10)fVar2);
  *param_1 = (float)((float10)fVar1 * fVar4 - fVar5 * fVar7);
  param_1[3] = (float)((float10)fVar1 * fVar8 + fVar5 * (float10)fVar2);
  return;
}


