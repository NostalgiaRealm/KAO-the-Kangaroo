/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d11 reviewed_ilt_target_004a7bf0
 * Signature and identifiers may be inferred. Body: 00401d11-00401d15
 * Decompiler message: 
 */

int reviewed_ilt_target_004a7bf0(undefined4 param_1,float param_2,float param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 - param_2 < 0.001) {
    return 0x3ff;
  }
  iVar1 = __ftol();
  if (iVar1 < 0) {
    return 1;
  }
  iVar2 = 9;
  if (iVar1 < 10) {
    iVar2 = iVar1;
  }
  return 1 << ((byte)iVar2 & 0x1f);
}

