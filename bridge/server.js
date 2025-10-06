const WebSocket = require('ws');
const grpc = require('@grpc/grpc-js');
const protoLoader = require('@grpc/proto-loader');
const path = require('path');

const PROTO_PATH = path.join(__dirname, '..', 'proto', 'media.proto');
const packageDef = protoLoader.loadSync(PROTO_PATH, {
  keepCase: false,
  longs: String,
  enums: String,
  defaults: true,
  oneofs: true
});
const mediaProto = grpc.loadPackageDefinition(packageDef).media;

const GRPC_BACKEND_ADDR = process.env.GRPC_BACKEND_ADDR || 'localhost:50051';

const wss = new WebSocket.Server({ port: 8080 });
console.log('WebSocket bridge listening on ws://0.0.0.0:8080');

wss.on('connection', (ws, req) => {
  console.log('Device connected from', req.socket.remoteAddress);

  const client = new mediaProto.MediaStreamer(GRPC_BACKEND_ADDR, grpc.credentials.createInsecure());
  const call = client.StreamMedia((err, resp) => {
    if(err) console.error('gRPC stream error:', err);
    else console.log('gRPC stream ended, response:', resp);
  });

  ws.on('message', (msg) => {
    if(typeof msg === 'string'){
      try{
        const header = JSON.parse(msg);
        ws._lastHeader = header;
      }catch(e){
        console.error('Invalid header JSON', e);
      }
      return;
    }
    const payload = Buffer.from(msg);
    const header = ws._lastHeader || { type: 'unknown', fmt: 'bin', ts: Date.now() };
    const chunk = {
      type: header.type || 'video',
      data: payload,
      ts: header.ts || Date.now(),
      fmt: header.fmt || '',
      width: header.width || 0,
      height: header.height || 0,
      sample_rate: header.sample_rate || 0,
      channels: header.channels || 0,
    };
    call.write(chunk);
  });

  ws.on('close', () => {
    console.log('Device disconnected, ending gRPC call');
    call.end();
  });

  ws.on('error', (err) => {
    console.error('WS error', err);
    call.end();
  });
});
