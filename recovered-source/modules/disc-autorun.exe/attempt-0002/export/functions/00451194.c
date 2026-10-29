/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00451194 FUN_00451194
 * Signature and identifiers may be inferred. Body: 00451194-004511bf
 * Decompiler message: 
 */

void FUN_00451194(int *param_1)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x4c))();
  FUN_0042f864(param_1);
  FUN_004505b8(param_1[0x81],cVar1 == '\0');
  return;
}

