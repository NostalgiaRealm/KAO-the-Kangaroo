/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457d24 FUN_00457d24
 * Signature and identifiers may be inferred. Body: 00457d24-00457d59
 * Decompiler message: 
 */

int FUN_00457d24(char *param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar2 = param_1;
  do {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    pcVar3 = pcVar2;
    do {
      if (cVar1 == '\0') {
        *pcVar3 = '\0';
        return (int)pcVar3 - (int)param_1;
      }
      if (cVar1 == '\n') {
        pcVar2 = pcVar3 + 2;
        pcVar3[0] = '\r';
        pcVar3[1] = '\n';
        break;
      }
      *pcVar3 = cVar1;
      pcVar2 = pcVar3 + 1;
      if (cVar1 != '\r') break;
      pcVar2 = pcVar3 + 2;
      pcVar3[1] = '\n';
      pcVar3 = param_2 + 1;
      cVar1 = *param_2;
      param_2 = pcVar3;
      pcVar3 = pcVar2;
    } while (cVar1 != '\n');
  } while( true );
}

