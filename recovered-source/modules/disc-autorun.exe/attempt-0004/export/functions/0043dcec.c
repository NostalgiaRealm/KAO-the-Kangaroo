/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043dcec FUN_0043dcec
 * Signature and identifiers may be inferred. Body: 0043dcec-0043dd58
 * Decompiler message: 
 */

undefined4 FUN_0043dcec(int *param_1,int param_2,char param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((param_3 == '\0') &&
      (uVar1 = FUN_00402fbc(param_1,(int)&PTR_FUN_00439e00), (char)uVar1 != '\0')) &&
     (iVar2 = (**(code **)(*param_1 + 0x34))(), param_2 == iVar2)) {
    uVar3 = FUN_0043ef54((int)param_1);
  }
  else {
    for (iVar2 = FUN_0043dcbc((int)param_1); (iVar2 != 0 && (*(int *)(iVar2 + 0x48) == 0));
        iVar2 = *(int *)(iVar2 + 0x58)) {
    }
    if (iVar2 != 0) {
      uVar3 = *(undefined4 *)(iVar2 + 0x48);
    }
  }
  return uVar3;
}

