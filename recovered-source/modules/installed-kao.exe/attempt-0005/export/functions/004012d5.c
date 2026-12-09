/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004012d5 reviewed_ilt_target_00441d10
 * Signature and identifiers may be inferred. Body: 004012d5-004012d9
 * Decompiler message: 
 */

uint reviewed_ilt_target_00441d10(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  
  if ((DAT_00546db4 == 0) || ((&DAT_00549edc)[DAT_00546db4 * 3] != 0)) {
    thunk_FUN_0043ffd0(s__else__without__if___004d2620);
  }
  iVar2 = DAT_00546db4;
  uVar4 = 0xffffffff;
  bVar5 = DAT_00546db4 != 0;
  (&DAT_00549edc)[DAT_00546db4 * 3] = 1;
  if (bVar5) {
    puVar1 = &DAT_00549ee0;
    do {
      uVar3 = *puVar1;
      if (puVar1[2] != 0) {
        uVar3 = ~uVar3;
      }
      uVar4 = uVar4 & uVar3;
      puVar1 = puVar1 + 3;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  if ((uVar4 & 0xf) == 0) {
    thunk_FUN_0043ffd0(s_dead_code_after_ELSE_004d2604);
  }
  return uVar4 & 0xf;
}

