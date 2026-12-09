/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045ee60 reviewed_ilt_target_0045ee60
 * Signature and identifiers may be inferred. Body: 0045ee60-0045ef0a
 * Decompiler message: 
 */

int reviewed_ilt_target_0045ee60(char *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  
  iVar2 = 0;
  if (0 < DAT_00566248) {
    puVar3 = &DAT_00566c80;
    do {
      iVar1 = __strcmpi((char *)*puVar3,param_1);
      if (iVar1 == 0) {
        if (puVar3[2] != 0) {
          thunk_FUN_0042ebd0(s_animdef___s__duplicated_access_004db030);
        }
        puVar3[2] = 1;
        iVar2 = puVar3[1];
        if (iVar2 == 0) goto LAB_0045eed3;
        goto LAB_0045eed9;
      }
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 3;
    } while (iVar2 < DAT_00566248);
  }
  if ((param_2 == 0) && (iVar2 == DAT_00566248)) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,param_1);
  }
LAB_0045eed3:
  iVar2 = param_2;
  if (param_2 == 0) {
    return -1;
  }
LAB_0045eed9:
  iVar1 = thunk_FUN_00413e50(&DAT_005660d0,iVar2);
  if (iVar1 < 0) {
    thunk_FUN_0042ec60(s_ANIMDEF___s__anim___s__not_found_004db080,param_1,iVar2);
  }
  return iVar1;
}

