/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022ca thunk_FUN_00451800
 * Signature and identifiers may be inferred. Body: 004022ca-004022ce
 * Decompiler message: 
 */

char * thunk_FUN_00451800(char *param_1,char *param_2,undefined4 param_3)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  char acStack_100 [256];
  
  thunk_FUN_00473ec0(param_3);
  pcVar5 = param_1;
  pcVar2 = param_2;
  if (*param_2 == '\0') {
    *param_1 = '\0';
    return param_1;
  }
  do {
    if (*pcVar2 == '#') {
      pcVar6 = pcVar2 + 1;
      pcVar2 = _strchr(pcVar6,0x23);
      if (pcVar2 == (char *)0x0) {
        thunk_FUN_0042ec60(s_lang_Convert____Invalid_input____004d4da8,param_2);
      }
      _strncpy(acStack_100,pcVar6,(int)pcVar2 - (int)pcVar6);
      acStack_100[(int)pcVar2 - (int)pcVar6] = '\0';
      iVar3 = thunk_FUN_00473140(acStack_100,param_1);
      if (iVar3 == 0) {
        thunk_FUN_0042ec60(s_lang_Convert____Key_not_found____004d4d68,param_3,acStack_100,param_2);
      }
      uVar4 = 0xffffffff;
      pcVar6 = param_1;
      do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
      } while (cVar1 != '\0');
      pcVar5 = pcVar5 + (~uVar4 - 1);
    }
    else {
      *pcVar5 = *pcVar2;
      pcVar5 = pcVar5 + 1;
    }
    pcVar2 = pcVar2 + 1;
    if (*pcVar2 == '\0') {
      *pcVar5 = '\0';
      return param_1;
    }
  } while( true );
}

