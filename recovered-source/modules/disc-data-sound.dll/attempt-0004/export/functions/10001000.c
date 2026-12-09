/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10001000 FUN_10001000
 * Signature and identifiers may be inferred. Body: 10001000-100010a4
 * Decompiler message: 
 */

bool __cdecl FUN_10001000(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int *piStack_38;
  undefined4 *puStack_34;
  undefined4 *puStack_30;
  undefined4 uStack_2c;
  undefined2 local_28;
  undefined2 local_26;
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined2 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  undefined4 local_4;
  
  local_26 = (undefined2)param_1;
  uVar1 = param_1 << ((byte)(param_2 >> 4) & 0x1f);
  local_28 = 1;
  local_18 = 0;
  local_14 = 0x14;
  local_1c = CONCAT22((short)param_2,(short)uVar1);
  local_20 = (uVar1 & 0xffff) * param_3;
  local_c = 0;
  local_24 = param_3;
  local_8 = 0;
  local_4 = 0;
  uStack_2c = 0;
  puStack_34 = &local_14;
  local_10 = 0x4001;
  puStack_30 = &DAT_10007d20;
  piStack_38 = DAT_10007e70;
  iVar2 = (**(code **)(*DAT_10007e70 + 0xc))();
  if (iVar2 != 0) {
    return false;
  }
  iVar2 = (**(code **)(*DAT_10007d20 + 0x38))(DAT_10007d20,&piStack_38);
  return (bool)('\x01' - (iVar2 != 0));
}

