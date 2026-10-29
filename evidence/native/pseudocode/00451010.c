// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00451010

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00451010(undefined4 *param_1,float param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_c [3];
  
  param_1[6] = param_2;
  puVar3 = param_1 + 0xc;
  param_1[5] = 0;
  thunk_FUN_00450b60(puVar3,*param_1,param_1[1],param_2,param_1[2]);
  uVar1 = param_1[1];
  if ((float)uVar1 <= param_2 + (float)_DAT_004c7470) {
    thunk_FUN_00450b60(local_c,*param_1,uVar1,param_2 - (float)_DAT_004c7470,param_1[2]);
    puVar2 = local_c;
  }
  else {
    thunk_FUN_00450b60(local_c,*param_1,uVar1,param_2 + (float)_DAT_004c7470,param_1[2]);
    puVar2 = puVar3;
    puVar3 = local_c;
  }
  thunk_FUN_00450eb0(param_1,puVar2,puVar3);
  thunk_FUN_0042ebd0(s_path_SetTime___f_004d4cfc,(double)(float)param_1[6]);
  return;
}


