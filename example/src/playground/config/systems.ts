import {
  updateEntity,
  updateScreen,
  type Entity,
  type EntityUpdate,
  type ScreenUpdate,
  type System,
  type TileNode,
  type TileNodeInitializer,
} from 'rngine';
import { getAssets } from '../../assets/assetsManager';
import { SCREEN_HEIGHT, SCREEN_WIDTH } from './consts';
import { playerState } from './state';

const { Idle, Appearing, Run, Jump, Fall, Double_Jump } =
  getAssets('Playground') ?? {};

export const systems: System[] = [
  {
    screen: true,
    collisions: [{ a: 'player', b: 'platform' }],
    entities: ['player', 'platform_1'],
    onTick: ({ entities, collisions, screen }) => {
      console.log(entities);
      const player = entities![0] as Entity;
      const playerTile = player.tile as TileNode;

      const playerUpdate: EntityUpdate = {
        id: 'player',
        tile: {},
      };

      const playerTileUpdate = playerUpdate.tile as TileNodeInitializer;

      if (playerState.targetVx !== player?.vx) {
        playerUpdate.vx = playerState.targetVx;
      }

      let screenUpdate: ScreenUpdate = {};

      const setShapeWithAnchor = (
        newWidth: number,
        newHeight: number,
        newAsset?: number
      ) => {
        playerUpdate.shape = { width: newWidth, height: newHeight };
        playerTileUpdate.asset = newAsset;
        playerTileUpdate.loop = true;
        playerTileUpdate.progress = 0;

        if ('height' in player.shape) {
          const heightDiff = newHeight - player.shape.height;
          playerUpdate.py = player.py - heightDiff / 2;
        }
      };

      if (!!collisions![0] && collisions![0].ny > 0) {
        if (
          playerState.canRefillJumps &&
          playerState.availableJumps < 2 &&
          playerTile.asset !== Appearing
        ) {
          playerState.availableJumps = 2;
        }

        if (playerState.targetVx === 0) {
          if (playerTile.asset !== Idle && playerTile.asset !== Appearing) {
            setShapeWithAnchor(21, 29, Idle);
          } else if (
            playerTile.asset === Appearing &&
            playerTile.progress === 1
          ) {
            playerUpdate.shape = { width: 21, height: 29 };
            playerTileUpdate.asset = Idle;
            playerTileUpdate.loop = true;
            playerTileUpdate.progress = 0;
          }
        } else if (playerTile.asset !== Run) {
          setShapeWithAnchor(23, 30, Run);
        }
      } else {
        playerState.canRefillJumps = true;

        if (
          player.vy < 0 &&
          playerTile.asset !== Jump &&
          playerTile.asset !== Double_Jump
        ) {
          setShapeWithAnchor(21, 31, Jump);
        } else if (
          player.vy > 0 &&
          playerTile.asset !== Fall &&
          playerTile.asset !== Double_Jump
        ) {
          setShapeWithAnchor(23, 29, Fall);
        } else if (
          playerTile.asset === Double_Jump &&
          playerTile.progress === 1
        ) {
          setShapeWithAnchor(23, 31, Jump);
        }
      }

      if (player.px > SCREEN_WIDTH && screen!.px < SCREEN_WIDTH) {
        screenUpdate.px = SCREEN_WIDTH * 1.5;
      } else if (player.px < SCREEN_WIDTH && screen!.px > SCREEN_WIDTH) {
        screenUpdate.px = SCREEN_WIDTH * 0.5;
      }

      if (player.py > SCREEN_HEIGHT && screen!.py < SCREEN_HEIGHT) {
        screenUpdate.py = SCREEN_HEIGHT * 1.5;
      } else if (player.py < SCREEN_HEIGHT && screen!.py > SCREEN_HEIGHT) {
        screenUpdate.py = SCREEN_HEIGHT * 0.5;
      }

      if (
        typeof playerUpdate.vx !== 'undefined' ||
        typeof playerTileUpdate.asset !== 'undefined' ||
        typeof playerUpdate.shape !== 'undefined'
      ) {
        updateEntity(playerUpdate);
      }

      if (
        typeof screenUpdate.px !== 'undefined' ||
        typeof screenUpdate.py !== 'undefined'
      ) {
        updateScreen(screenUpdate);
      }
    },
  },
];
