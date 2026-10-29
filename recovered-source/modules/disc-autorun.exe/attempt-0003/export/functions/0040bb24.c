/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040bb24 FUN_0040bb24
 * Signature and identifiers may be inferred. Body: 0040bb24-0040bb58
 * Decompiler message: 
 */

PCNZCH FUN_0040bb24(undefined *param_1,undefined *param_2)

{
  char *pcVar1;
  byte *pbVar2;
  PCNZCH pCVar3;
  PCNZCH pCVar4;
  
  pCVar4 = (PCNZCH)0x0;
  pcVar1 = FUN_00403f2c(param_1);
  pbVar2 = FUN_00403f2c(param_2);
  pCVar3 = FUN_0040bbe8(pbVar2,pcVar1);
  if (pCVar3 != (PCNZCH)0x0) {
    pCVar4 = pCVar3 + (1 - (int)pbVar2);
  }
  return pCVar4;
}

