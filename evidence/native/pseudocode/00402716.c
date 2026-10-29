// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402716

void thunk_FUN_0043ffd0(undefined4 param_1)

{
  undefined1 auStack_400 [1024];
  
  FUN_004b364e(auStack_400,&DAT_004d2144,*DAT_0054c07c,DAT_0054c07c[1]);
  thunk_FUN_0042ebd0(auStack_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,auStack_400);
  }
  FUN_004b437a(auStack_400,param_1,&stack0x00000008);
  thunk_FUN_0042ebd0(&DAT_004cdf80,auStack_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,&DAT_004cdf80,auStack_400);
  }
  FUN_004b364e(auStack_400,&DAT_004d20e4);
  thunk_FUN_0042ebd0(auStack_400);
  if (DAT_0054c070 != 0) {
    FUN_004b4122(DAT_0054c070,auStack_400);
  }
  DAT_005495c0 = DAT_005495c0 + 1;
  return;
}


