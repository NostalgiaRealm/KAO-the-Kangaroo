/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f46 thunk_FUN_004538e0
 * Signature and identifiers may be inferred. Body: 00401f46-00401f4a
 * Decompiler message: 
 */

void thunk_FUN_004538e0(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  switch(param_1) {
  case 1:
    uVar1 = DAT_0055a904;
    uVar2 = DAT_0055a8cc;
    uVar3 = DAT_0055a8d8;
    break;
  case 2:
    uVar1 = DAT_0055a908;
    uVar2 = DAT_0055a8d4;
    uVar3 = DAT_0055a8c8;
    break;
  case 3:
    uVar1 = DAT_0055a90c;
    uVar2 = DAT_0055a8e4;
    uVar3 = DAT_0055a8d0;
    break;
  case 4:
    uVar1 = DAT_0055a910;
    uVar2 = DAT_0055a8ec;
    uVar3 = DAT_0055a8e0;
    break;
  case 5:
    uVar1 = DAT_0055a914;
    uVar2 = DAT_0055a8dc;
    uVar3 = DAT_0055a8e8;
    break;
  default:
    goto switchD_004538ee_default;
  }
  thunk_FUN_004479d0(DAT_00522d70,DAT_00632c88,DAT_00628c74,uVar1,0,uVar2,uVar3);
switchD_004538ee_default:
  return;
}

