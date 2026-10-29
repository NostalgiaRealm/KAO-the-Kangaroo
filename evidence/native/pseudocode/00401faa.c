// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401faa

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00485850(void)

{
  float fVar1;
  float in_stack_00000010;
  float in_stack_00000014;
  float in_stack_00000018;
  float in_stack_0000001c;
  float in_stack_00000020;
  float in_stack_00000024;
  uint in_stack_00000044;
  
  in_stack_0000001c = in_stack_0000001c - in_stack_00000010;
  in_stack_00000020 = in_stack_00000020 - in_stack_00000014;
  in_stack_00000024 = in_stack_00000024 - in_stack_00000018;
  fVar1 = SQRT(in_stack_0000001c * in_stack_0000001c +
               in_stack_00000020 * in_stack_00000020 + in_stack_00000024 * in_stack_00000024);
  if (_DAT_004c7084 < fVar1) {
    fVar1 = _DAT_004c707c / fVar1;
    in_stack_0000001c = in_stack_0000001c * fVar1;
    in_stack_00000020 = in_stack_00000020 * fVar1;
    in_stack_00000024 = in_stack_00000024 * fVar1;
  }
  fVar1 = (float)((float10)in_stack_00000044 * (float10)_DAT_004c7878);
  _DAT_0057e5b4 = in_stack_0000001c * fVar1;
  _DAT_0057e5b8 = in_stack_00000020 * fVar1;
  _DAT_0057e5bc = in_stack_00000024 * fVar1;
  return 0;
}


