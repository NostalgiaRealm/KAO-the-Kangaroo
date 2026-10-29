/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba457 FUN_004ba457
 * Signature and identifiers may be inferred. Body: 004ba457-004ba49e
 * Decompiler message: 
 */

undefined4 FUN_004ba457(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  DAT_00648110 = CallDLL(DAT_00648118,0,0x140);
  if (DAT_00648110 == 0) {
    return 0;
  }
  DAT_00648108 = 0;
  DAT_0064810c = 0;
  DAT_00648100 = DAT_00648110;
  DAT_00648114 = uVar1;
  DAT_006480e8 = 0x10;
  return 1;
}

