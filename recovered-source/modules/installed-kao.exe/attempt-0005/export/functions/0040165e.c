/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040165e thunk_FUN_0043e3b0
 * Signature and identifiers may be inferred. Body: 0040165e-00401662
 * Decompiler message: 
 */

bool thunk_FUN_0043e3b0(int param_1,int param_2)

{
  int iVar1;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  iVar1 = DAT_0063575c + param_1 * 0x4c;
  if (*(char *)(DAT_0063575c + 0x48 + param_1 * 0x4c) != '\0') {
    if (param_2 == 0) {
      fStack_8 = DAT_00578d28 + 64.0;
      uStack_c = DAT_00578d24;
      uStack_4 = DAT_00578d2c;
      iVar1 = thunk_FUN_004a61d0(&uStack_c,iVar1 + 0x20,iVar1 + 0x2c);
      return iVar1 != 0;
    }
    thunk_FUN_0042ec60(s_z_____bInside___does_not_work_w__004d1ccc);
  }
  return false;
}

