/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00404100 FUN_00404100
 * Signature and identifiers may be inferred. Body: 00404100-00404106;00404108-00404126
 * Decompiler message: 
 */

void FUN_00404100(undefined *param_1,undefined1 *param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0;
  if (param_2 != (undefined1 *)0x0) {
    iVar2 = *(int *)(param_2 + -4);
    iVar3 = -iVar2;
  }
  puVar1 = FUN_00405a8f(param_1,iVar3);
  FUN_00405a24(puVar1,param_2,iVar2);
  return;
}

