/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043de20 FUN_0043de20
 * Signature and identifiers may be inferred. Body: 0043de20-0043de44
 * Decompiler message: 
 */

undefined4 FUN_0043de20(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 * 0x200 + 0x68 + DAT_0063573c);
  if (*piVar1 != 0) {
    *piVar1 = 0;
    return 1;
  }
  return 0;
}

