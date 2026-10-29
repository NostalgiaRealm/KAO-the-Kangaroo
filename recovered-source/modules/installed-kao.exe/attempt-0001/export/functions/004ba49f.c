/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba49f FUN_004ba49f
 * Signature and identifiers may be inferred. Body: 004ba49f-004ba4c9
 * Decompiler message: 
 */

uint FUN_004ba49f(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_00648110;
  while( true ) {
    if (DAT_00648110 + DAT_0064810c * 0x14 <= uVar1) {
      return 0;
    }
    if ((uint)(param_1 - *(int *)(uVar1 + 0xc)) < 0x100000) break;
    uVar1 = uVar1 + 0x14;
  }
  return uVar1;
}

