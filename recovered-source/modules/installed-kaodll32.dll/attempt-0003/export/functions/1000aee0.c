/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000aee0 entry
 * Signature and identifiers may be inferred. Body: 1000aee0-1000afa8
 * Decompiler message: 
 */

char * entry(undefined4 param_1,int param_2,undefined4 param_3)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = 1;
  if (param_2 == 1) {
    DAT_100168a8 = DAT_100168a8 + 1;
  }
  else if (param_2 == 0) {
    if (DAT_100168a8 < 1) {
      return (char *)0x0;
    }
    DAT_100168a8 = DAT_100168a8 + -1;
  }
  if ((param_2 == 1) || (param_2 == 2)) {
    if (DAT_1001d030 != (code *)0x0) {
      iVar2 = (*DAT_1001d030)(param_1,param_2,param_3);
    }
    pcVar1 = (char *)0x0;
    if (iVar2 != 0) {
      iVar2 = FUN_1000adc0(param_1,param_2);
      goto LAB_1000af59;
    }
LAB_1000af67:
    if (pcVar1 != (char *)0x0) goto LAB_1000af75;
  }
  else {
LAB_1000af59:
    pcVar1 = (char *)0x0;
    if (iVar2 != 0) {
      pcVar1 = FUN_10001407(param_1,param_2);
      goto LAB_1000af67;
    }
  }
  if (param_2 == 1) {
    FUN_1000cd70();
  }
LAB_1000af75:
  if ((param_2 == 0) || (param_2 == 3)) {
    iVar2 = FUN_1000adc0(param_1,param_2);
    if (iVar2 == 0) {
      pcVar1 = (char *)0x0;
    }
    if ((pcVar1 != (char *)0x0) && (DAT_1001d030 != (code *)0x0)) {
      pcVar1 = (char *)(*DAT_1001d030)(param_1,param_2,param_3);
    }
  }
  return pcVar1;
}

