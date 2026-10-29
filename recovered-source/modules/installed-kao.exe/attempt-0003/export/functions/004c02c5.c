/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c02c5 explicit_registered_callback_004c02c5
 * Signature and identifiers may be inferred. Body: 004c02c5-004c02fc
 * Decompiler message: 
 */

undefined4 explicit_registered_callback_004c02c5(int param_1)

{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  
  if (param_1 == 0) {
    puVar3 = &DAT_00647e20;
    uVar4 = 2;
    pcVar1 = DAT_00647e20;
  }
  else {
    puVar3 = &DAT_00647e24;
    uVar4 = 0x15;
    pcVar1 = DAT_00647e24;
  }
  uVar2 = 0;
  if (pcVar1 != (code *)0x0) {
    if (pcVar1 != (code *)0x1) {
      *puVar3 = 0;
      (*pcVar1)(uVar4);
    }
    uVar2 = 1;
  }
  return uVar2;
}

