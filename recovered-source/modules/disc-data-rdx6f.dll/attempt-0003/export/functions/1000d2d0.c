/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000d2d0 explicit_callback_body_1000d2d0
 * Signature and identifiers may be inferred. Body: 1000d2d0-1000d331
 * Decompiler message: 
 */

undefined4 explicit_callback_body_1000d2d0(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  code *pcVar3;
  undefined4 uVar4;
  
  uVar2 = 1;
  FUN_10009f7d(1);
  if (param_1 == 0) {
    puVar1 = &DAT_100ded3c;
    uVar4 = 2;
    pcVar3 = DAT_100ded3c;
  }
  else {
    puVar1 = &DAT_100ded40;
    uVar4 = 0x15;
    pcVar3 = DAT_100ded40;
  }
  if (pcVar3 == (code *)0x0) {
    FUN_10009fde(1);
    uVar2 = 0;
  }
  else if (pcVar3 == (code *)0x1) {
    FUN_10009fde(1);
  }
  else {
    *puVar1 = 0;
    FUN_10009fde(1);
    (*pcVar3)(uVar4);
  }
  return uVar2;
}

