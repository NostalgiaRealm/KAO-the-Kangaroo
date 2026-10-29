/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040239c reviewed_ilt_target_004ad6f0
 * Signature and identifiers may be inferred. Body: 0040239c-004023a0
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_004ad6f0(undefined4 param_1)

{
  undefined4 uStack_40c;
  int iStack_408;
  int iStack_404;
  undefined1 auStack_400 [1024];
  
  FUN_004b364e(auStack_400,s_misc_WorldMap_WIN__s_tga_004dfff4,param_1);
  thunk_FUN_004528e0(&uStack_40c,&iStack_408,&iStack_404,auStack_400);
  if ((iStack_408 != 0x300) || (iStack_404 != 0x240)) {
    thunk_FUN_0042ec60(s__s__must_be_Targa__ix_i_32bit__n_004dffc0,auStack_400,0x300,0x240,
                       iStack_408,iStack_404);
  }
  return uStack_40c;
}

