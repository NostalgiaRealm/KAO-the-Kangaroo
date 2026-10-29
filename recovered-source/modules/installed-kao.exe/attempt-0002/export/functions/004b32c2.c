/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b32c2 FUN_004b32c2
 * Signature and identifiers may be inferred. Body: 004b32c2-004b32ef
 * Decompiler message: 
 */

uint FUN_004b32c2(int param_1)

{
  uint uVar1;
  
  if (1 < DAT_004e0afc) {
    uVar1 = FUN_004b6f3b(param_1,0x103);
    return uVar1;
  }
  return *(ushort *)(PTR_DAT_004e08f0 + param_1 * 2) & 0x103;
}

