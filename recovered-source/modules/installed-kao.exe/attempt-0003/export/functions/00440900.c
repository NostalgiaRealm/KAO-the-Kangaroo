/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00440900 reviewed_ilt_target_00440900
 * Signature and identifiers may be inferred. Body: 00440900-00440934
 * Decompiler message: 
 */

char * reviewed_ilt_target_00440900(char *param_1,char param_2)

{
  char cVar1;
  bool bVar2;
  
  bVar2 = false;
  cVar1 = *param_1;
  do {
    if (cVar1 == '\0') {
      return (char *)0x0;
    }
    if (cVar1 == '\"') {
      bVar2 = !bVar2;
    }
    else if ((cVar1 == param_2) && (!bVar2)) {
      return param_1;
    }
    cVar1 = param_1[1];
    param_1 = param_1 + 1;
  } while( true );
}

