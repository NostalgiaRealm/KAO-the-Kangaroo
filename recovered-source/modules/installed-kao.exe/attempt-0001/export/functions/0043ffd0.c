/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043ffd0 FUN_0043ffd0
 * Signature and identifiers may be inferred. Body: 0043ffd0-004400a5
 * Decompiler message: 
 */

void FUN_0043ffd0(undefined4 param_1)

{
  undefined1 local_400 [1024];
  
  FUN_004b364e(local_400,&DAT_004d2144,*DAT_0054c07c,DAT_0054c07c[1]);
  thunk_FUN_0042ebd0(local_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,local_400);
  }
  FUN_004b437a(local_400,param_1,&stack0x00000008);
  thunk_FUN_0042ebd0(&DAT_004cdf80,local_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,&DAT_004cdf80,local_400);
  }
  FUN_004b364e(local_400,&DAT_004d20e4);
  thunk_FUN_0042ebd0(local_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,local_400);
  }
  DAT_005495c0 = DAT_005495c0 + 1;
  return;
}

