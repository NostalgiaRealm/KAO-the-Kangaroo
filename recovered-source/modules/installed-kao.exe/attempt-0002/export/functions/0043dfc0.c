/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043dfc0 FUN_0043dfc0
 * Signature and identifiers may be inferred. Body: 0043dfc0-0043dfee
 * Decompiler message: 
 */

undefined4 FUN_0043dfc0(int param_1,int param_2)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 * 0x200 + DAT_0063573c);
  *puVar1 = (uint)(param_2 == 0) << 4 | *puVar1 & 0xffffffef;
  return 1;
}

