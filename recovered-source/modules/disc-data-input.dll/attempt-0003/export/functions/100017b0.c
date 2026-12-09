/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100017b0 FUN_100017b0
 * Signature and identifiers may be inferred. Body: 100017b0-10001889
 * Decompiler message: 
 */

int FUN_100017b0(void)

{
  int iVar1;
  
  iVar1 = (**(code **)(*DAT_1000a558 + 0xc))(DAT_1000a558,&DAT_10008240,&DAT_1000a560,0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x19e);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x2c))(DAT_1000a560,DWORD_ARRAY_10001ef0);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a1);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x34))(DAT_1000a560,DAT_1000a264,5);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a4);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a560 + 0x1c))(DAT_1000a560);
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1a7);
    return iVar1;
  }
  OutputDebugStringA(s_Mouse_init_done_succesfull_10009304);
  return 0;
}

