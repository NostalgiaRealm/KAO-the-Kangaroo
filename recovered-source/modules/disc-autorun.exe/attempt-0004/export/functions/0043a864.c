/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a864 FUN_0043a864
 * Signature and identifiers may be inferred. Body: 0043a864-0043a894
 * Decompiler message: 
 */

undefined4 FUN_0043a864(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = FUN_004374a4(param_1);
  if (cVar1 != '\0') {
    iVar2 = FUN_00402fd4(*(int **)(param_1 + 0x10),(int)&PTR_reviewed_launcher_0043756c_00436db4);
    if (*(short *)(iVar2 + 0x68) == *(short *)(*(int *)(param_1 + 0x18) + 0x54)) {
      return CONCAT31((int3)(CONCAT22((short)((uint)iVar2 >> 0x10),*(short *)(iVar2 + 0x68)) >> 8),1
                     );
    }
  }
  return 0;
}

