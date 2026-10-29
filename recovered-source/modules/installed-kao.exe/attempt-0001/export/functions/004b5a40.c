/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b5a40 FUN_004b5a40
 * Signature and identifiers may be inferred. Body: 004b5a40-004b5ada
 * Decompiler message: 
 */

void FUN_004b5a40(undefined8 *param_1,int param_2,int param_3,undefined4 param_4)

{
  char *pcVar1;
  char *pcVar2;
  
  DAT_00647c3c = (int *)FUN_004bdac1(*param_1);
  DAT_00647c44 = DAT_00647c3c[1] + -1;
  pcVar1 = (char *)((uint)(*DAT_00647c3c == 0x2d) + param_2);
  FUN_004bda4a(pcVar1,param_3,DAT_00647c3c);
  DAT_00647c48 = DAT_00647c44 < DAT_00647c3c[1] + -1;
  DAT_00647c44 = DAT_00647c3c[1] + -1;
  if ((DAT_00647c44 < -4) || (param_3 <= DAT_00647c44)) {
    FUN_004b5adb(param_1,param_2,param_3,param_4);
  }
  else {
    if ((bool)DAT_00647c48) {
      do {
        pcVar2 = pcVar1;
        pcVar1 = pcVar2 + 1;
      } while (*pcVar2 != '\0');
      pcVar2[-1] = '\0';
    }
    FUN_004b5b02(param_1,param_2,param_3);
  }
  return;
}

