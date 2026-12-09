/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a440 FUN_0043a440
 * Signature and identifiers may be inferred. Body: 0043a440-0043a49b
 * Decompiler message: 
 */

undefined4 FUN_0043a440(int *param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  PCNZCH pCVar3;
  PCNZCH pCVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  iVar1 = FUN_00403d68(*param_1);
  iVar2 = FUN_00403d68((int)param_2);
  if (iVar2 <= iVar1) {
    iVar1 = FUN_00403d68((int)param_2);
    pCVar3 = FUN_00403f2c(param_2);
    pCVar4 = FUN_00403f2c((undefined *)*param_1);
    iVar1 = FUN_00408058(pCVar4,pCVar3,iVar1);
    if (iVar1 == 0) {
      uVar5 = 1;
      iVar1 = FUN_00403d68((int)param_2);
      FUN_00403fb0(param_1,1,iVar1);
    }
  }
  return uVar5;
}

