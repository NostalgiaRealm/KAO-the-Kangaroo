// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004013b1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00420f10(float *param_1,float *param_2,undefined4 param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  undefined4 uVar7;
  undefined1 auStack_40 [48];
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
  fVar1 = *param_1;
  fVar5 = fVar1 - *param_2;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar4 = param_2[1];
  fVar6 = fVar3 - param_2[2];
  thunk_FUN_0042cad0(auStack_40);
  param_4 = param_4 * (float)_DAT_004c7230;
  thunk_FUN_0042ce10(auStack_40,param_4);
  thunk_FUN_0042ce50(auStack_40,param_4);
  thunk_FUN_0042ce90(auStack_40,param_4);
  fpatan((float10)(fVar2 - fVar4),
         SQRT((float10)fVar5 * (float10)fVar5 + (float10)fVar6 * (float10)fVar6));
  uVar7 = __ftol();
  thunk_FUN_0042d0c0(auStack_40,uVar7);
  fpatan((float10)fVar5,(float10)fVar6);
  uVar7 = __ftol();
  thunk_FUN_0042d230(auStack_40,uVar7);
  fStack_10 = fVar1;
  fStack_c = fVar2;
  fStack_8 = fVar3;
  thunk_FUN_0042dc00(param_3,auStack_40);
  return;
}


