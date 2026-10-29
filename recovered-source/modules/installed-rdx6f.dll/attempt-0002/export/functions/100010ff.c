/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010ff thunk_FUN_10003190
 * Signature and identifiers may be inferred. Body: 100010ff-10001103
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_10003190(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 auStack_1f8 [24];
  uint uStack_198;
  undefined4 uStack_15c;
  undefined4 auStack_fc [63];
  
  puVar2 = auStack_fc;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = auStack_1f8;
  for (iVar1 = 0x3f; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  auStack_fc[0] = 0xfc;
  auStack_1f8[0] = 0xfc;
  (**(code **)(*DAT_100bed48 + 0xc))(DAT_100bed48,auStack_1f8,auStack_fc);
  _DAT_10025d30 = uStack_15c;
  DAT_10025d2c = ~uStack_198 >> 0xe & 1;
  return;
}

