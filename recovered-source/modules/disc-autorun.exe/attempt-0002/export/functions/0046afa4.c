/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046afa4 FUN_0046afa4
 * Signature and identifiers may be inferred. Body: 0046afa4-0046b049
 * Decompiler message: 
 */

undefined4 FUN_0046afa4(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar1 = *(int *)(param_1 + 0x161);
  uVar2 = *(undefined4 *)(param_1 + 0x13d);
  *(undefined4 *)(iVar1 + 0x10) = **(undefined4 **)(param_1 + 0x14);
  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 4);
  if ((*(int *)(param_1 + 0xc0) != 0) && (*(int *)(iVar1 + 0x44) == 0)) {
    FUN_0046ac64(iVar1,(char)*(undefined4 *)(iVar1 + 0x48));
  }
  for (iVar4 = 0; iVar4 < *(int *)(param_1 + 0x105); iVar4 = iVar4 + 1) {
    FUN_0046ab00(iVar1,(int)*(short *)*param_2 >> ((byte)uVar2 & 0x1f),1);
    param_2 = param_2 + 1;
  }
  puVar3 = *(undefined4 **)(param_1 + 0x14);
  *puVar3 = *(undefined4 *)(iVar1 + 0x10);
  puVar3[1] = *(undefined4 *)(iVar1 + 0x14);
  if (*(int *)(param_1 + 0xc0) != 0) {
    if (*(int *)(iVar1 + 0x44) == 0) {
      *(int *)(iVar1 + 0x44) = *(int *)(param_1 + 0xc0);
      *(int *)(iVar1 + 0x48) = *(int *)(iVar1 + 0x48) + 1;
      *(uint *)(iVar1 + 0x48) = *(uint *)(iVar1 + 0x48) & 7;
    }
    *(int *)(iVar1 + 0x44) = *(int *)(iVar1 + 0x44) + -1;
  }
  return 1;
}

