import type { ScreenInitializer } from 'rngine';
import { getAssets } from '../../assets/assetsManager';
import { SCREEN_HEIGHT, SCREEN_WIDTH, WORLD_HEIGHT } from './consts';

const { Background_Tile } = getAssets('Playground');

export const screen: ScreenInitializer = {
  px: SCREEN_WIDTH / 2,
  py: WORLD_HEIGHT - SCREEN_HEIGHT / 2,
  width: SCREEN_WIDTH,
  height: SCREEN_HEIGHT,
  tile: {
    asset: Background_Tile,
    objectFit: 'none',
    repeat: 'repeat',
  },
  color: '#fff',
};
