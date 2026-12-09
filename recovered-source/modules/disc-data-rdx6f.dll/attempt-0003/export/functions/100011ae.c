/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100011ae thunk_FUN_100013a0
 * Signature and identifiers may be inferred. Body: 100011ae-100011b2
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100013a0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  
  thunk_FUN_10001470();
  iVar2 = DirectDrawCreate(&DAT_10025e20 + param_1 * 0xbf1,&DAT_100bed30,0);
  if (iVar2 != 0) {
    puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
    pcVar3 = thunk_FUN_10003470(iVar2);
    (*(code *)*puVar1)(pcVar3);
  }
  iVar2 = (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100180d0,&DAT_100bed34);
  if (iVar2 != 0) {
    (**(code **)(DAT_100de130 + 0xc))(s_Invalid_DirectX_version__Must_be_1001ca30);
  }
  (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  (**(code **)*DAT_100bed30)(DAT_100bed30,&DAT_100183f0,&DAT_100bed38);
  return;
}

