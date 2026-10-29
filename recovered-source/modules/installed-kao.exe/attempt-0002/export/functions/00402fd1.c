/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402fd1 thunk_FUN_0043e470
 * Signature and identifiers may be inferred. Body: 00402fd1-00402fd5
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e470(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  iVar1 = DAT_0063575c + param_1 * 0x4c;
  if (*(char *)(DAT_0063575c + 0x48 + param_1 * 0x4c) == '\0') {
    return 0;
  }
  fStack_8 = DAT_00578d28 + 64.0;
  uStack_c = DAT_00578d24;
  uStack_4 = DAT_00578d2c;
  uVar2 = thunk_FUN_004a61d0(&uStack_c,iVar1 + 0x20,iVar1 + 0x2c);
  return uVar2;
}

