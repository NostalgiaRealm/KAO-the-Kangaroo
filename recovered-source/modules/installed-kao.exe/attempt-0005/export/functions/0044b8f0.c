/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044b8f0 reviewed_ilt_target_0044b8f0
 * Signature and identifiers may be inferred. Body: 0044b8f0-0044b9c2
 * Decompiler message: 
 */

void reviewed_ilt_target_0044b8f0(void)

{
  undefined4 uVar1;
  float10 fVar2;
  
  uVar1 = (*DAT_005ccd64)(0);
  uVar1 = (*DAT_005ccd5c)(uVar1);
  uVar1 = (*DAT_005ccd58)(uVar1);
  thunk_FUN_00495230(uVar1);
  thunk_FUN_00439440(DAT_004d3468);
  thunk_FUN_00447f50();
  thunk_FUN_00418fa0();
  thunk_FUN_00448350(&DAT_00557c90,&DAT_005581bc,0x10,s_demos_win_demos_def_004d31cc);
  thunk_FUN_00448350(&DAT_00557760,&DAT_005581c0,0x40,s_world_levels_def_004d31b8);
  if (DAT_005581bc == 0) {
    thunk_FUN_0042ec60(s_no_demos_in_list__004d31a0);
  }
  if (DAT_005581c0 == 0) {
    thunk_FUN_0042ec60(s_no_levels_in_list__004d3188);
  }
  thunk_FUN_004a5480();
  (*DAT_005ccd80)(DAT_004d2d4c);
  fVar2 = (float10)thunk_FUN_0045a3c0(DAT_004d2d4c);
  DAT_004d5da8 = (float)fVar2;
  thunk_FUN_004070e0(DAT_004d5da4);
  thunk_FUN_004b0500();
  thunk_FUN_00458740();
  DAT_005581b4 = 1;
  return;
}

