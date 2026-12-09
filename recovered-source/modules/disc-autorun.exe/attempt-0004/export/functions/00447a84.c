/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447a84 reviewed_launcher_00447a84
 * Signature and identifiers may be inferred. Body: 00447a84-00447ab9
 * Decompiler message: 
 */

void reviewed_launcher_00447a84(int param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x20c) == 0) {
    reviewed_launcher_00431318(param_1,param_2);
  }
  else {
    uVar1 = FUN_0042d260(*(int *)(param_1 + 0x20c),0xb043,*(undefined4 *)(param_2 + 4),
                         *(undefined4 *)(param_2 + 8));
    *(undefined4 *)(param_2 + 0xc) = uVar1;
  }
  return;
}

