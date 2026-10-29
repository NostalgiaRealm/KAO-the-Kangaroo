/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ca10 reviewed_launcher_0043ca10
 * Signature and identifiers may be inferred. Body: 0043ca10-0043ca47
 * Decompiler message: 
 */

void reviewed_launcher_0043ca10
               (int param_1,undefined4 param_2,undefined4 param_3,code *param_4,undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = FUN_0043c948(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      uVar2 = FUN_0043c958(param_1,iVar3);
      (*param_4)(param_5,uVar2);
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

