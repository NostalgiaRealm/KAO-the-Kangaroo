/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00419de0 FUN_00419de0
 * Signature and identifiers may be inferred. Body: 00419de0-00419f56
 * Decompiler message: 
 */

void FUN_00419de0(undefined4 *param_1,int param_2,undefined4 param_3,int param_4,undefined4 param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_c8;
  undefined2 local_c4;
  undefined2 local_c2;
  undefined2 local_c0;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_84;
  undefined1 local_80 [64];
  undefined1 local_40 [64];
  
  local_84 = *(undefined4 *)(&DAT_00522e48 + param_2 * 0x18);
  param_2 = param_2 * 0x18;
  local_94 = *param_1;
  local_c8 = 0x24;
  local_90 = param_1[1];
  local_c4 = 0;
  local_c2 = 0;
  local_c0 = 0;
  local_8c = param_1[2];
  if (param_4 != 0) {
    thunk_FUN_0042dc50(local_80,&local_c8);
    thunk_FUN_0042db20(local_40,param_5);
    thunk_FUN_0042cbd0(local_80,local_80,local_40);
    thunk_FUN_0042dc00(&local_c8,local_80);
  }
  iVar1 = thunk_FUN_00413e00(*(undefined4 *)(&DAT_00522e44 + param_2));
  if (0 < iVar1) {
    uVar2 = thunk_FUN_00413dd0(*(undefined4 *)(&DAT_00522e44 + param_2),0);
    uVar4 = DAT_00557d3c >> 2;
    uVar3 = __ftol();
    thunk_FUN_004173b0(*(undefined4 *)(&DAT_00522e44 + param_2),param_3);
    thunk_FUN_004136d0(*(undefined4 *)(&DAT_00522e44 + param_2),0,uVar4 % uVar2,0,
                       (uVar4 + 1) % uVar2,(float)uVar3,&local_c8,param_4,3);
    return;
  }
  thunk_FUN_00415d70(*(undefined4 *)(&DAT_00522e44 + param_2),&local_c8,param_4,0xffffffff);
  return;
}

