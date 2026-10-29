/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004029c8 reviewed_ilt_target_00457b70
 * Signature and identifiers may be inferred. Body: 004029c8-004029cc
 * Decompiler message: 
 */

char * reviewed_ilt_target_00457b70(char param_1,int param_2)

{
  char *pcVar1;
  int _Val;
  int _Val_00;
  
  _Val_00 = (int)param_1;
  pcVar1 = _strchr(&DAT_004d5d54,_Val_00);
  if (pcVar1 == (char *)0x0) {
    _Val = FUN_004b4ce5(_Val_00);
    pcVar1 = _strchr(&DAT_004d5d54,_Val);
    if (pcVar1 == (char *)0x0) {
      if (param_2 != 0) {
        thunk_FUN_0042ec60(s_Font___c___0x_02X__not_loaded_004d5dc0,_Val_00,_Val_00);
      }
      pcVar1 = _strchr(&DAT_004d5d54,0x20);
    }
  }
  return pcVar1 + -0x4d5d54;
}

