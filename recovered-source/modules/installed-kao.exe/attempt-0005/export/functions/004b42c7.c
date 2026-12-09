/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b42c7 FUN_004b42c7
 * Signature and identifiers may be inferred. Body: 004b42c7-004b435f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004b42c7(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  if (DAT_00647c04 == 1) {
    uVar1 = CallDLL(param_1);
    CallDLL(uVar1);
  }
  _DAT_00647c00 = 1;
  DAT_00647bfc = (undefined1)param_3;
  if (param_2 == 0) {
    if ((DAT_00649604 != (undefined4 *)0x0) &&
       (puVar2 = (undefined4 *)(DAT_00649600 - 4), DAT_00649604 <= puVar2)) {
      do {
        if ((code *)*puVar2 != (code *)0x0) {
          (*(code *)*puVar2)();
        }
        puVar2 = puVar2 + -1;
      } while (DAT_00649604 <= puVar2);
    }
    FUN_004b4360(&DAT_004cc724,&DAT_004cc92c);
  }
  FUN_004b4360(&DAT_004cca30,&DAT_004ccc38);
  if (param_3 == 0) {
    DAT_00647c04 = 1;
    CallDLL(param_1);
  }
  return;
}

