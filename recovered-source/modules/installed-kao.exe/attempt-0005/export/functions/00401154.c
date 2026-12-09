/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401154 reviewed_ilt_target_00421240
 * Signature and identifiers may be inferred. Body: 00401154-00401158
 * Decompiler message: 
 */

void reviewed_ilt_target_00421240(void)

{
  int iVar1;
  
  DAT_00523854 = DAT_00523854 + 1;
  if (DAT_00523854 == 0x28) {
    iVar1 = thunk_FUN_004406d0(&DAT_004cf634);
    if (iVar1 == -1) {
      thunk_FUN_0042ec60(s_Ty_pizdo__ma_byc_klatka_z_nazwa_T_004cf604);
    }
    thunk_FUN_0043fcf0(iVar1,2,0);
  }
  return;
}

