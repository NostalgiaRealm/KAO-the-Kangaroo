/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f04c FUN_0041f04c
 * Signature and identifiers may be inferred. Body: 0041f04c-0041f07c
 * Decompiler message: 
 */

char * FUN_0041f04c(int *param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  pcVar1 = (char *)*param_1;
  if (*param_1 != 0) {
    for (pcVar1 = (char *)*param_1; pcVar2 = pcVar1, *pcVar1 == ' '; pcVar1 = pcVar1 + 1) {
    }
    for (; (*pcVar2 != '\0' && (*pcVar2 != ',')); pcVar2 = pcVar2 + 1) {
    }
    if (*pcVar2 == ',') {
      *pcVar2 = '\0';
      pcVar2 = pcVar2 + 1;
    }
    *param_1 = (int)pcVar2;
  }
  return pcVar1;
}

