/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ab68 reviewed_launcher_0041ab68
 * Signature and identifiers may be inferred. Body: 0041ab68-0041ab80
 * Decompiler message: 
 */

void reviewed_launcher_0041ab68(int param_1,int *param_2)

{
  if (*(int *)(param_1 + 0x20) != 0) {
    if (*(char *)(param_1 + 0x24) == '\0') {
      FUN_0041aedc(param_1,param_2);
    }
    else {
      FUN_0041ae50(param_1,param_2);
    }
  }
  return;
}

