/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d658 reviewed_launcher_0044d658
 * Signature and identifiers may be inferred. Body: 0044d658-0044d695
 * Decompiler message: 
 */

void reviewed_launcher_0044d658(int param_1,char *param_2)

{
  char cVar1;
  undefined4 extraout_ECX;
  
  FUN_004311b8(param_1,param_2);
  FUN_00403020(*(int **)(param_1 + 0x24),param_2,extraout_ECX);
  if ((*param_2 == '\b') || (*param_2 == ' ')) {
    cVar1 = (**(code **)(**(int **)(param_1 + 0x24) + 0xb8))();
    if (cVar1 == '\0') {
      *param_2 = '\0';
    }
  }
  return;
}

