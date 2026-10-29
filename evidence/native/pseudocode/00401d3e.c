// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401d3e

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00450cc0(int *param_1,undefined4 *param_2,int param_3,int param_4,int param_5,
                       int param_6)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  int aiStack_c [3];
  
  iVar2 = thunk_FUN_0049a540(param_3 * 0x24,0x363,s_C__Tate_Tatuator_denis_asrc_kf_c_004d4cd0);
  *param_1 = iVar2;
  param_1[3] = param_6;
  param_1[2] = param_4;
  iVar2 = 0;
  param_1[1] = param_3;
  param_1[4] = param_5;
  param_1[5] = 0;
  param_1[7] = 0;
  *(undefined2 *)(param_1 + 0xf) = 0;
  *(undefined2 *)((int)param_1 + 0x3e) = 0;
  *(undefined2 *)(param_1 + 0x10) = 0;
  param_1[0xb] = 0x3f800000;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar3 = (undefined4 *)(*param_1 + iVar2);
    iVar2 = iVar2 + 0x24;
    *puVar3 = *param_2;
    puVar3[1] = param_2[1];
    puVar3[2] = param_2[2];
    param_2 = param_2 + 3;
  }
  thunk_FUN_00450a40(*param_1,param_1[1],param_4);
  piVar5 = param_1 + 0xc;
  param_1[5] = 0;
  param_1[6] = 0;
  thunk_FUN_00450b60(piVar5,*param_1,param_1[1],0,param_1[2]);
  uVar1 = param_1[1];
  if ((double)uVar1 <= _DAT_004c7470) {
    thunk_FUN_00450b60(aiStack_c,*param_1,uVar1,0xbdcccccd,param_1[2]);
    piVar4 = aiStack_c;
  }
  else {
    thunk_FUN_00450b60(aiStack_c,*param_1,uVar1,0x3dcccccd,param_1[2]);
    piVar4 = piVar5;
    piVar5 = aiStack_c;
  }
  thunk_FUN_00450eb0(param_1,piVar4,piVar5);
  thunk_FUN_0042ebd0(s_path_SetTime___f_004d4cfc,(double)(float)param_1[6]);
  return;
}


