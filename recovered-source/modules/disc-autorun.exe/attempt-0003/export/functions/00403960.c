/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403960 FUN_00403960
 * Signature and identifiers may be inferred. Body: 00403960-00403992
 * Decompiler message: 
 */

bool FUN_00403960(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  puVar3 = DAT_0047d4a0;
  puVar4 = &DAT_0047d4a0;
  for (iVar2 = 0xb; iVar1 = DAT_0047d034, iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  LOCK();
  DAT_0047d034 = 0;
  UNLOCK();
  return (bool)('\x01' - (iVar1 != 0));
}

