/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045be64 FUN_0045be64
 * Signature and identifiers may be inferred. Body: 0045be64-0045beaa
 * Decompiler message: 
 */

void FUN_0045be64(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,0,0x1c);
  *(undefined4 **)(param_1 + 0x1a6) = puVar1;
  *puVar1 = FUN_0045bd7c;
  puVar1[1] = FUN_0045be28;
  puVar1[2] = FUN_0045bd34;
  puVar1[3] = &LAB_0045bd6c;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 1;
  return;
}

