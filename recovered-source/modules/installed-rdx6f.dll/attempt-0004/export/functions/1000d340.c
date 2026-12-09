/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000d340 explicit_callback_body_1000d340
 * Signature and identifiers may be inferred. Body: 1000d340-1000d3a1
 * Decompiler message: 
 */

undefined4 explicit_callback_body_1000d340(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  code *pcVar3;
  undefined4 uVar4;
  
  uVar2 = 1;
  FUN_10009fed(1);
  if (param_1 == 0) {
    puVar1 = &DAT_100ded34;
    uVar4 = 2;
    pcVar3 = DAT_100ded34;
  }
  else {
    puVar1 = &DAT_100ded38;
    uVar4 = 0x15;
    pcVar3 = DAT_100ded38;
  }
  if (pcVar3 == (code *)0x0) {
    FUN_1000a04e(1);
    uVar2 = 0;
  }
  else if (pcVar3 == (code *)0x1) {
    FUN_1000a04e(1);
  }
  else {
    *puVar1 = 0;
    FUN_1000a04e(1);
    (*pcVar3)(uVar4);
  }
  return uVar2;
}

