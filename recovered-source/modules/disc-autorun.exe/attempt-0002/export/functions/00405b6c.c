/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00405b6c FUN_00405b6c
 * Signature and identifiers may be inferred. Body: 00405b6c-00405b99
 * Decompiler message: 
 */

void FUN_00405b6c(undefined *param_1,char *param_2)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  
  uVar2 = 0xffffffff;
  pcVar3 = param_2;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  FUN_00405a8f(param_1,-(~uVar2 - 1));
  FUN_00405a24(param_1,param_2,~uVar2 - 1);
  return;
}

