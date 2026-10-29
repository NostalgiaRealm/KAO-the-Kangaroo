/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040801c FUN_0040801c
 * Signature and identifiers may be inferred. Body: 0040801c-00408056
 * Decompiler message: 
 */

bool FUN_0040801c(undefined *param_1,undefined *param_2)

{
  int iVar1;
  PCNZCH lpString2;
  int cchCount1;
  PCNZCH lpString1;
  
  iVar1 = FUN_00403d68((int)param_2);
  lpString2 = FUN_00403f2c(param_2);
  cchCount1 = FUN_00403d68((int)param_1);
  lpString1 = FUN_00403f2c(param_1);
  iVar1 = CompareStringA(0x400,1,lpString1,cchCount1,lpString2,iVar1);
  return iVar1 == 2;
}

