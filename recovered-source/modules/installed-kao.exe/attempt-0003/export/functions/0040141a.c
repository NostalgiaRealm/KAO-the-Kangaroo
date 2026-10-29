/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040141a thunk_FUN_0045d210
 * Signature and identifiers may be inferred. Body: 0040141a-0040141e
 * Decompiler message: 
 */

void thunk_FUN_0045d210(int param_1)

{
  undefined1 auStack_400 [1024];
  
  if (param_1 < 0) {
    thunk_FUN_0042ec60(s_no_music_track__004daab0);
  }
  if (1000 < param_1) {
    param_1 = param_1 - param_1 % 1000;
  }
  DAT_004daa8c = param_1;
  thunk_FUN_00406d00();
  FUN_004b364e(auStack_400,s_waves_win_stracks__d_adp_004daa90,param_1);
  thunk_FUN_004066f0(auStack_400);
  DAT_005658d8 = 1;
  return;
}

