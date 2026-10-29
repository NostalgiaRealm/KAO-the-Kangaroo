/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045beb8 FUN_0045beb8
 * Signature and identifiers may be inferred. Body: 0045beb8-0045bf25
 * Decompiler message: 
 */

undefined4 FUN_0045beb8(int *param_1)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  
  puVar1 = (undefined4 *)param_1[5];
  iVar3 = FUN_00459318();
  if (iVar3 == 0) {
    if (puVar1[9] != 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x29;
      (**(code **)*param_1)();
    }
    *(undefined4 *)(*param_1 + 0x14) = 0x74;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    puVar2 = (undefined1 *)puVar1[8];
    *puVar2 = 0xff;
    puVar2[1] = 0xd9;
    iVar3 = 2;
  }
  *puVar1 = puVar1[8];
  puVar1[1] = iVar3;
  puVar1[9] = 0;
  return 1;
}

