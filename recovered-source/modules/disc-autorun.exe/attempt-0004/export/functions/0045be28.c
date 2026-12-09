/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045be28 FUN_0045be28
 * Signature and identifiers may be inferred. Body: 0045be28-0045be62
 * Decompiler message: 
 */

void FUN_0045be28(int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)((int)param_1 + 0x1a6);
  *puVar1 = FUN_0045bd7c;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 1;
  (**(code **)(*param_1 + 0x10))();
  (*(code *)**(undefined4 **)((int)param_1 + 0x1aa))();
  param_1[0x27] = 0;
  return;
}

