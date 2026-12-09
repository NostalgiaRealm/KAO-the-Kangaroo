/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466268 FUN_00466268
 * Signature and identifiers may be inferred. Body: 00466268-004662af
 * Decompiler message: 
 */

undefined4 FUN_00466268(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)param_1[5];
  iVar2 = FUN_00459334();
  if (iVar2 != 0x1000) {
    *(undefined4 *)(*param_1 + 0x14) = 0x24;
    (**(code **)*param_1)();
  }
  *puVar1 = puVar1[6];
  puVar1[1] = 0x1000;
  return 1;
}

