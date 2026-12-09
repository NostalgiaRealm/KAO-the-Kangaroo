/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10001890 FUN_10001890
 * Signature and identifiers may be inferred. Body: 10001890-1000199a
 * Decompiler message: 
 */

int FUN_10001890(void)

{
  int iVar1;
  char *pcVar2;
  undefined1 *puVar3;
  char *pcVar4;
  
  iVar1 = (**(code **)(*DAT_1000a558 + 0xc))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b2);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x2c))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b5);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x34))();
  if (iVar1 < 0) {
    FUN_10002f28((uint *)&DAT_1000907c,(uint *)s_C__xl_input_input_cpp_10009080,0x1b8);
    return iVar1;
  }
  iVar1 = (**(code **)(*DAT_1000a55c + 0x1c))(DAT_1000a55c);
  if (iVar1 < 0) {
    pcVar2 = FUN_100019a0(iVar1);
    puVar3 = &stack0xfffffbd8;
    pcVar4 = s_Acquire___s_10009340;
    FUN_10003212(puVar3,(byte *)s_Acquire___s_10009340);
    (*DAT_1000a568)(&stack0xfffffbd8,puVar3,pcVar4,pcVar2);
    return iVar1;
  }
  OutputDebugStringA(s_Keyboard_init_done_succesfull_10009320);
  return 0;
}

