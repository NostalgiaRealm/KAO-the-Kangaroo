/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045c2e4 FUN_0045c2e4
 * Signature and identifiers may be inferred. Body: 0045c2e4-0045c36b
 * Decompiler message: 
 */

undefined4 FUN_0045c2e4(int *param_1)

{
  int iVar1;
  
  if (((param_1[4] == 0xcd) || (param_1[4] == 0xce)) && (param_1[0xf] != 0)) {
    (**(code **)(*(int *)((int)param_1 + 0x196) + 4))();
    param_1[4] = 0xd0;
  }
  else if (param_1[4] != 0xd0) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  while ((param_1[0x23] <= param_1[0x25] && (*(int *)(*(int *)((int)param_1 + 0x1a6) + 0x14) == 0)))
  {
    iVar1 = (*(code *)**(undefined4 **)((int)param_1 + 0x1a6))();
    if (iVar1 == 0) {
      return 0;
    }
  }
  param_1[4] = 0xcf;
  return 1;
}

