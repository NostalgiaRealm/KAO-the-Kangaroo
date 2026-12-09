/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004af9d0 FUN_004af9d0
 * Signature and identifiers may be inferred. Body: 004af9d0-004afbb0
 * Decompiler message: 
 */

void FUN_004af9d0(int param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  int iVar1;
  char **ppcVar2;
  int *piVar3;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  char *local_34 [5];
  int local_20;
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  pcStack_8 = reviewed_callback_004c54c8;
  local_c = ExceptionList;
  local_34[3] = (char *)0x0;
  local_34[4] = (char *)0x0;
  local_20 = 0;
  local_4 = 1;
  ExceptionList = &local_c;
  thunk_FUN_004737d0(param_2,0,0,1,1);
  local_4 = 2;
  local_34[0] = s_BonusItems_Easy_004e043c;
  local_34[1] = s_BonusItems_Normal_004e0424;
  local_34[2] = s_BonusItems_Hard_004e0410;
  param_2 = 0;
  thunk_FUN_004727e0(s_MaxBonuses_004e0450,&param_2);
  if (param_4 == '\0') {
    *(undefined4 *)(param_1 + 0x108) = param_2;
  }
  else {
    *(undefined4 *)(param_1 + 0x10c) = param_2;
  }
  ppcVar2 = local_34;
  piVar3 = (int *)(param_1 + 0x3c);
  local_38 = 3;
  do {
    local_44 = 0;
    local_3c = 0;
    local_40 = 0;
    param_1 = 0;
    thunk_FUN_00473ec0(*ppcVar2);
    thunk_FUN_004727e0(s_Bonus0_004e0408,&local_44);
    thunk_FUN_004727e0(s_Bonus2_004e0400,&local_3c);
    thunk_FUN_004727e0(s_Bonus5_004e03f8,&local_40);
    thunk_FUN_004727e0(s_Bonus6_004e03f0,&param_1);
    if (param_4 == '\0') {
      piVar3[3] = piVar3[3] + param_1 * 10 + local_44;
      *piVar3 = *piVar3 + local_40;
      piVar3[-3] = piVar3[-3] + local_3c;
      piVar3[0xc] = param_1 * 10 + local_44;
      piVar3[9] = local_40;
      piVar3[6] = local_3c;
    }
    else {
      piVar3[0x15] = local_44 + param_1 * 10;
      piVar3[0x12] = local_40;
      piVar3[0xf] = local_3c;
    }
    ppcVar2 = ppcVar2 + 1;
    piVar3 = piVar3 + 1;
    local_38 = local_38 + -1;
  } while (local_38 != 0);
  local_4 = 3;
  thunk_FUN_00473bd0();
  local_4 = 0xffffffff;
  if (local_20 != 0) {
    iVar1 = local_20 + -4;
    FUN_004b3526(local_20,0x10,*(undefined4 *)(local_20 + -4),thunk_FUN_0040e270);
    thunk_FUN_0049a740(iVar1,0x69,s_c__tate_tatuator_denis_ainc_safe_004cd338);
  }
  ExceptionList = local_c;
  return;
}

