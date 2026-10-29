/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ca68 FUN_0045ca68
 * Signature and identifiers may be inferred. Body: 0045ca68-0045ca9e
 * Decompiler message: 
 */

void FUN_0045ca68(int *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0x1c);
  *(undefined4 **)((int)param_1 + 0x196) = puVar1;
  *puVar1 = FUN_0045c898;
  puVar1[1] = &LAB_0045c9e0;
  puVar1[2] = 0;
  FUN_0045c688(param_1);
  return;
}

