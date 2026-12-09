/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402644 thunk_FUN_0043efa0
 * Signature and identifiers may be inferred. Body: 00402644-00402648
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043efa0(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (DAT_00635798 != 0) {
    do {
      thunk_FUN_004ab700(DAT_00635794,0x3f800000,0x3f800000,0x3e4ccccd,0x3f800000,0,0);
      uVar1 = uVar1 + 1;
    } while (uVar1 < DAT_00635798);
  }
  return 1;
}

