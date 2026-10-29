/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467084 FUN_00467084
 * Signature and identifiers may be inferred. Body: 00467084-004670d8
 * Decompiler message: 
 */

void FUN_00467084(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  if ((*(int *)((int)param_1 + 0xd5) != 0) ||
     (((iVar1 = param_1[4], iVar1 != 0x65 && (iVar1 != 0x66)) && (iVar1 != 0x67)))) {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x12;
    *(int *)(iVar1 + 0x18) = param_1[4];
    (**(code **)*param_1)();
  }
  (*(code *)**(undefined4 **)((int)param_1 + 0x151))(param_1,param_2,param_3,param_4);
  return;
}

