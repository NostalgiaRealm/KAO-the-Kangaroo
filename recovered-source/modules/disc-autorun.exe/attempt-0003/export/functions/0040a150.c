/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040a150 FUN_0040a150
 * Signature and identifiers may be inferred. Body: 0040a150-0040a1a1
 * Decompiler message: 
 */

undefined4 FUN_0040a150(undefined *param_1)

{
  char *pcVar1;
  byte *pbVar2;
  PCNZCH pCVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  
  iVar6 = 7;
  piVar4 = &DAT_0047d5bc;
  puVar5 = &DAT_0047d5d8;
  while( true ) {
    if (*piVar4 == 0) {
      return 0;
    }
    pcVar1 = FUN_00403f2c(param_1);
    pbVar2 = FUN_00403f2c((undefined *)*piVar4);
    pCVar3 = FUN_0040bbe8(pbVar2,pcVar1);
    if (pCVar3 != (PCNZCH)0x0) break;
    puVar5 = puVar5 + 1;
    piVar4 = piVar4 + 1;
    iVar6 = iVar6 + -1;
    if (iVar6 == 0) {
      return 0;
    }
  }
  return *puVar5;
}

