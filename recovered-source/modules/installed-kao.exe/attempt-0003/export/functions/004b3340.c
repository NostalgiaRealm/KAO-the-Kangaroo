/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b3340 FUN_004b3340
 * Signature and identifiers may be inferred. Body: 004b3340-004b3367
 * Decompiler message: 
 */

uint FUN_004b3340(int param_1)

{
  uint uVar1;
  
  if (1 < DAT_004e0afc) {
    uVar1 = FUN_004b6f3b(param_1,4);
    return uVar1;
  }
  return (byte)PTR_DAT_004e08f0[param_1 * 2] & 4;
}

