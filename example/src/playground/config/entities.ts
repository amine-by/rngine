import type { EntityInitializer } from 'rngine';
import { getAssets } from '../../assets/assetsManager';
import {
  CEIL_HEIGHT,
  GROUND_HEIGHT,
  PLATFORM_TILE_HEIGHT,
  PLATFORM_TILE_WIDTH,
  SCREEN_WIDTH,
  WALL_HEIGHT,
  WALL_WIDTH,
  WORLD_HEIGHT,
  WORLD_WIDTH,
} from './consts';

const {
  Appearing,
  Top_Left_Grass,
  Top_Grass,
  Top_Right_Grass,
  Center_Left_Dirt,
  Center_Dirt,
  Center_Right_Dirt,
  Bottom_Left_Dirt,
  Bottom_Dirt,
  Bottom_Right_Dirt,
} = getAssets('Playground');

export const entities: EntityInitializer[] = [
  {
    id: 'player',
    px: SCREEN_WIDTH / 2,
    py: WORLD_HEIGHT - GROUND_HEIGHT - 96 / 2,
    shape: { width: 96, height: 96 },
    tile: {
      asset: Appearing,
    },
    mass: 5,
  },
  {
    id: 'platform_ground',
    px: WORLD_WIDTH / 2,
    py: WORLD_HEIGHT - GROUND_HEIGHT / 2,
    shape: { width: WORLD_WIDTH, height: GROUND_HEIGHT },
    color: 'saddlebrown',
  },
  {
    id: 'ceil',
    px: WORLD_WIDTH / 2,
    py: CEIL_HEIGHT / 2,
    shape: { width: WORLD_WIDTH, height: CEIL_HEIGHT },
    color: 'saddlebrown',
  },
  {
    id: 'wall_left',
    px: WALL_WIDTH / 2,
    py: CEIL_HEIGHT + WALL_HEIGHT / 2,
    shape: {
      width: WALL_WIDTH,
      height: WALL_HEIGHT,
    },
    color: 'saddlebrown',
  },
  {
    id: 'wall_right',
    px: WORLD_WIDTH - WALL_WIDTH / 2,
    py: CEIL_HEIGHT + WALL_HEIGHT / 2,
    shape: {
      width: WALL_WIDTH,
      height: WALL_HEIGHT,
    },
    color: 'saddlebrown',
  },
  {
    id: 'platform_1',
    px: WORLD_WIDTH - WALL_WIDTH - (PLATFORM_TILE_WIDTH * 3) / 2,
    py: WORLD_HEIGHT - GROUND_HEIGHT - (PLATFORM_TILE_HEIGHT * 3) / 2,
    shape: {
      width: PLATFORM_TILE_WIDTH * 3,
      height: PLATFORM_TILE_HEIGHT * 3,
    },
    tile: {
      cols: 3,
      cells: [
        {
          asset: Top_Left_Grass,
        },
        {
          asset: Top_Grass,
        },
        {
          asset: Top_Right_Grass,
        },
        {
          asset: Center_Left_Dirt,
        },
        {
          asset: Center_Dirt,
        },
        {
          asset: Center_Right_Dirt,
        },
        {
          asset: Bottom_Left_Dirt,
        },
        {
          asset: Bottom_Dirt,
        },
        {
          asset: Bottom_Right_Dirt,
        },
      ],
    },
  },
];
