/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022e3 reviewed_ilt_target_0045efe0
 * Signature and identifiers may be inferred. Body: 004022e3-004022e7
 * Decompiler message: 
 */

void reviewed_ilt_target_0045efe0(char *param_1)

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
        FUN_004b4710(puVar3[1]);
        return;
      }
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 3;
    } while (iVar2 < DAT_00566248);
  }
  if (iVar2 == DAT_00566248) {
    thunk_FUN_0042ec60(s_ANIMDEF__Variable___s__not_found_004db058,param_1);
  }
  FUN_004b4710(0);
  return;
}

