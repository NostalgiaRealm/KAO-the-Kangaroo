/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040f920 reviewed_ilt_target_0040f920
 * Signature and identifiers may be inferred. Body: 0040f920-0040f97c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reviewed_ilt_target_0040f920(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (_DAT_0052194c != 0) {
    do {
      thunk_FUN_0049a740(*(undefined4 *)(_DAT_00521948 + uVar1 * 8),0x4a,
                         s_C__Tate_Tatuator_denis_asrc_anim_004cde44);
      thunk_FUN_0049a740(*(undefined4 *)(_DAT_00521948 + 4 + uVar1 * 8),0x4b,
                         s_C__Tate_Tatuator_denis_asrc_anim_004cde44);
      uVar1 = uVar1 + 1;
    } while (uVar1 < _DAT_0052194c);
  }
  thunk_FUN_0049a740(_DAT_00521948,0x4d,s_C__Tate_Tatuator_denis_asrc_anim_004cde44);
  return;
}

