/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000845d FUN_1000845d
 * Signature and identifiers may be inferred. Body: 1000845d-10008477
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000845d(undefined4 param_1)

{
  int iVar1;
  
  if (DAT_100deb64 != (code *)0x0) {
    iVar1 = (*DAT_100deb64)(param_1);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

