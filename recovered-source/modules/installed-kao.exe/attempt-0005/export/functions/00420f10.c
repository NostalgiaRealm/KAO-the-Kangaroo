/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00420f10 FUN_00420f10
 * Signature and identifiers may be inferred. Body: 00420f10-00421036
 * Decompiler message: 
 */

void FUN_00420f10(float *param_1,float *param_2,undefined4 param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  undefined4 uVar7;
  undefined1 local_40 [48];
  float local_10;
  float local_c;
  float local_8;
  
  fVar1 = *param_1;
  fVar5 = fVar1 - *param_2;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar4 = param_2[1];
  fVar6 = fVar3 - param_2[2];
  thunk_FUN_0042cad0(local_40);
  param_4 = param_4 * 0.9;
  thunk_FUN_0042ce10(local_40,param_4);
  thunk_FUN_0042ce50(local_40,param_4);
  thunk_FUN_0042ce90(local_40,param_4);
  fpatan((float10)(fVar2 - fVar4),
         SQRT((float10)fVar5 * (float10)fVar5 + (float10)fVar6 * (float10)fVar6));
  uVar7 = __ftol();
  thunk_FUN_0042d0c0(local_40,uVar7);
  fpatan((float10)fVar5,(float10)fVar6);
  uVar7 = __ftol();
  thunk_FUN_0042d230(local_40,uVar7);
  local_10 = fVar1;
  local_c = fVar2;
  local_8 = fVar3;
  thunk_FUN_0042dc00(param_3,local_40);
  return;
}

