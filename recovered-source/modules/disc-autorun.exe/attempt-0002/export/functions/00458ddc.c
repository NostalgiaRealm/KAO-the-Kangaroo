/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458ddc FUN_00458ddc
 * Signature and identifiers may be inferred. Body: 00458ddc-00458e55
 * Decompiler message: 
 */

void FUN_00458ddc(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = *(int *)(param_2 + 8);
  iVar2 = *(int *)(iVar1 + 8);
  if (iVar2 == 0x701) {
    (**(code **)(*param_1 + 0xd8))(param_1,iVar1 + 0xc);
  }
  else if (iVar2 == 0x702) {
    FUN_00403020(param_1,0,param_3);
  }
  else if (iVar2 == 0x704) {
    uVar3 = FUN_00458e88((int)param_1,*(undefined4 *)(iVar1 + 0x18),*(uint *)(iVar1 + 0x1c));
    if ((char)uVar3 == '\0') {
      *(undefined4 *)(param_2 + 0xc) = 1;
    }
  }
  else if ((iVar2 == 0x708) &&
          (uVar3 = FUN_00458e58((int)param_1,*(undefined4 *)(iVar1 + 0xc),
                                *(undefined4 *)(iVar1 + 0x10)), (char)uVar3 == '\0')) {
    *(undefined4 *)(param_2 + 0xc) = 1;
  }
  return;
}

