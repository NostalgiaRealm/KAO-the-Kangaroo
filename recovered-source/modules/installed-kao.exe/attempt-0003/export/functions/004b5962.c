/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b5962 FUN_004b5962
 * Signature and identifiers may be inferred. Body: 004b5962-004b5a3f
 * Decompiler message: 
 */

undefined1 * FUN_004b5962(undefined8 *param_1,undefined1 *param_2,size_t param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 *puVar3;
  
  piVar1 = DAT_00647c3c;
  if (DAT_00647c40 == '\0') {
    piVar1 = (int *)FUN_004bdac1(*param_1);
    FUN_004bda4a(param_2 + (*piVar1 == 0x2d),piVar1[1] + param_3,piVar1);
  }
  else if (DAT_00647c44 == param_3) {
    iVar2 = (*DAT_00647c3c == 0x2d) + DAT_00647c44;
    param_2[iVar2] = 0x30;
    (param_2 + iVar2)[1] = 0;
  }
  puVar3 = param_2;
  if (*piVar1 == 0x2d) {
    *param_2 = 0x2d;
    puVar3 = param_2 + 1;
  }
  if (piVar1[1] < 1) {
    FUN_004b5b76(puVar3,1);
    *puVar3 = 0x30;
    puVar3 = puVar3 + 1;
  }
  else {
    puVar3 = puVar3 + piVar1[1];
  }
  if (0 < (int)param_3) {
    FUN_004b5b76(puVar3,1);
    *puVar3 = DAT_004e0b00;
    iVar2 = piVar1[1];
    if (iVar2 < 0) {
      if ((DAT_00647c40 != '\0') || (-iVar2 <= (int)param_3)) {
        param_3 = -iVar2;
      }
      FUN_004b5b76(puVar3 + 1,param_3);
      _memset(puVar3 + 1,0x30,param_3);
    }
  }
  return param_2;
}

