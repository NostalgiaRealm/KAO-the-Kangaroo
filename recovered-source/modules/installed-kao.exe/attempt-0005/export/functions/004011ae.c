/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011ae thunk_FUN_00440520
 * Signature and identifiers may be inferred. Body: 004011ae-004011b2
 * Decompiler message: 
 */

undefined4 thunk_FUN_00440520(char *param_1)

{
  int iVar1;
  
  iVar1 = __strcmpi(param_1,(char *)0x4d2338);
  if (iVar1 == 0) {
    return 0;
  }
  thunk_FUN_0043ffd0(s_expecting___s___but_found___s___004d2310,0x4d2338,param_1);
  return 0xffffffff;
}

