/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001000 interface_table_entry_10001000
 * Signature and identifiers may be inferred. Body: 10001000-100010ad
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 interface_table_entry_10001000(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0x500;
  iVar1 = DirectInputCreateA(DAT_1000a550,0x500,&DAT_1000a558,0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x3a);
    return 0;
  }
  iVar1 = FUN_10001890();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x3e);
    return 0;
  }
  if (iVar3 == 0) {
    DAT_1000a560 = 0;
  }
  else {
    iVar1 = FUN_100017b0();
    if (iVar1 < 0) {
      FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x43);
      return 0;
    }
  }
  puVar2 = &DAT_1000a430;
  for (iVar1 = 0x45; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_1000a260 = 0;
  _DAT_1000a42c = 0;
  return 1;
}

