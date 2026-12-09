/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00423cd0 reviewed_launcher_00423cd0
 * Signature and identifiers may be inferred. Body: 00423cd0-00423d1f
 * Decompiler message: 
 */

void reviewed_launcher_00423cd0(int param_1,LPRECT param_2)

{
  LONG LVar1;
  
  FUN_0042e73c();
  FUN_00417e44(*(int *)(param_1 + 0x1f0));
  LVar1 = FUN_00417da0(*(int **)(param_1 + 0x1f0),&DAT_00423d28);
  param_2->top = param_2->top + LVar1;
  InflateRect(param_2,-1,-1);
  if (*(char *)(param_1 + 0x138) != '\0') {
    InflateRect(param_2,-1,-1);
  }
  return;
}

