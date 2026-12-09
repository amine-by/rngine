import { loadAssets } from 'rngine';
import ASSETS from '.';

export type GameType = keyof typeof ASSETS;

type AssetsType = {
  [K in GameType]: Record<keyof (typeof ASSETS)[K], number>;
};

let assetsCache: AssetsType = {
  Playground: {
    Appearing: 0,
    Background_Tile: 0,
    Double_Jump: 0,
    Fall: 0,
    Idle: 0,
    Jump: 0,
    Run: 0,
    Top_Left_Grass: 0,
    Top_Grass: 0,
    Top_Right_Grass: 0,
    Center_Left_Dirt: 0,
    Center_Dirt: 0,
    Center_Right_Dirt: 0,
    Bottom_Left_Dirt: 0,
    Bottom_Dirt: 0,
    Bottom_Right_Dirt: 0,
  },
  Snake: {
    Body: 0,
    Body_Turning: 0,
    Food: 0,
    Head: 0,
    Tail: 0,
  },
};

export async function loadAssetsFor(game: GameType): Promise<void> {
  const loadedAssets = await loadAssets(ASSETS[game]);
  assetsCache = { ...assetsCache, [game]: loadedAssets };
}

export function getAssets<T extends GameType>(game: T): AssetsType[T] {
  return assetsCache[game];
}
