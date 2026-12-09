/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402bdf thunk_FUN_00458740
 * Signature and identifiers may be inferred. Body: 00402bdf-00402be3
 * Decompiler message: 
 */

void thunk_FUN_00458740(void)

{
  thunk_FUN_0042ebd0(s_Init__Menu_004d5f58);
  DAT_0055ac64 = 1;
  thunk_FUN_00458080();
  DAT_004d5d9c = thunk_FUN_0049e5c0(s_engine_mnu_move_004d5f44,0);
  DAT_004d5d98 = thunk_FUN_0049e5c0(s_engine_mnu_entr_004d5f30,0);
  DAT_0055ab38 = thunk_FUN_00453440(s_misc_menu_denis_eu_004d5f18,&DAT_00522c90,2,3,0);
  (*DAT_005ccdc4)(DAT_0055ab38,1);
  DAT_0055ac38 = thunk_FUN_00453440(s_misc_menu_b_volume_004d5f00,&DAT_00522c90,1,0,0);
  (*DAT_005ccdc4)(DAT_0055ac38,1);
  DAT_0055ac2c = thunk_FUN_00453440(s_misc_menu_s_volume_004d5ee8,&DAT_00522c90,1,0,0);
  (*DAT_005ccdc4)(DAT_0055ac2c,1);
  DAT_0055ac24 = thunk_FUN_00453440(s_misc_menu_b_gamma_004d5ed0,&DAT_00522c90,1,0,0);
  (*DAT_005ccdc4)(DAT_0055ac24,1);
  DAT_0055ab30 = thunk_FUN_00453440(s_misc_menu_s_volume_004d5ee8,&DAT_00522c90,1,0,0);
  (*DAT_005ccdc4)(DAT_0055ab30,1);
  return;
}

