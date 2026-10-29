/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040293c reviewed_ilt_target_004482e0
 * Signature and identifiers may be inferred. Body: 0040293c-00402940
 * Decompiler message: 
 */

void reviewed_ilt_target_004482e0(undefined4 *param_1,uint *param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if (*param_2 == 0) {
    *param_2 = 0;
    return;
  }
  do {
    thunk_FUN_0049a740(*param_1,0x86,s_C__Tate_Tatuator_denis_asrc_game_004d2d74);
    *param_1 = 0;
    uVar1 = uVar1 + 1;
    param_1 = param_1 + 1;
  } while (uVar1 < *param_2);
  *param_2 = 0;
  return;
}

