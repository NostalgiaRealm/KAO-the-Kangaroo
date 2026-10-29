/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00441da0 reviewed_ilt_target_00441da0
 * Signature and identifiers may be inferred. Body: 00441da0-00441dd9
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_00441da0(char *param_1)

{
  char *pcVar1;
  char cVar2;
  char *pcVar3;
  bool bVar4;
  
  bVar4 = false;
  cVar2 = *param_1;
  pcVar3 = param_1;
  while (cVar2 != '\0') {
    if (cVar2 == '\"') {
      bVar4 = (bool)(bVar4 ^ 1);
    }
    pcVar1 = pcVar3 + 1;
    pcVar3 = pcVar3 + 1;
    cVar2 = *pcVar1;
  }
  if (!bVar4) {
    return 1;
  }
  thunk_FUN_0043ffd0(s_String___s__must_have_even_numbe_004d263c,param_1);
  return 0;
}

