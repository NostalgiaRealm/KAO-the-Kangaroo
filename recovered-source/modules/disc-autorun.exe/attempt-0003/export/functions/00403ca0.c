/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403ca0 FUN_00403ca0
 * Signature and identifiers may be inferred. Body: 00403ca0-00403ccb
 * Decompiler message: 
 */

void FUN_00403ca0(int *param_1,char *param_2)

{
  uint uVar1;
  char *pcVar2;
  
  uVar1 = 0;
  pcVar2 = param_2;
  if (param_2 != (char *)0x0) {
    for (; *pcVar2 != '\0'; pcVar2 = pcVar2 + 4) {
      if (pcVar2[1] == '\0') {
LAB_00403cc1:
        pcVar2 = pcVar2 + 1;
        break;
      }
      if (pcVar2[2] == '\0') {
LAB_00403cc0:
        pcVar2 = pcVar2 + 1;
        goto LAB_00403cc1;
      }
      if (pcVar2[3] == '\0') {
        pcVar2 = pcVar2 + 1;
        goto LAB_00403cc0;
      }
    }
    uVar1 = (int)pcVar2 - (int)param_2;
  }
  FUN_00403bd0(param_1,(undefined4 *)param_2,uVar1);
  return;
}

