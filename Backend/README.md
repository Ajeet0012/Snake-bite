# Snake Game Backend

Enterprise-grade real-time MMO Snake-Lite game backend built with C++.

## Architecture

- **Core**: Tick engine, configuration, logging
- **Game**: Snake, Food, World, Collision detection, Game sessions
- **Networking**: WebSocket server (Boost.Beast), HTTP handlers
- **Matchmaking**: Room allocation, player matching
- **Services**: Redis caching, Kafka event streaming, Database client
- **Storage**: Repository pattern for data access
- **API**: REST controllers

## Prerequisites

- C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
- CMake 3.20+
- Boost 1.74+ (system, filesystem, thread)
- Protobuf 3.0+
- Redis (hiredis library)
- Kafka (librdkafka)
- PostgreSQL (libpq) or other database

## Building

### Linux/macOS

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

Or use the build script:

```bash
./scripts/build.sh Release
```

### Windows

```powershell
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

## Configuration

Edit `config/config.yaml` to configure:

- Server ports and host
- Game settings (tick rate, world size)
- Redis connection
- Kafka brokers
- Database connection
- Logging level

## Running

```bash
./build/SnakeGameBackend
```

The server will start on:
- HTTP: `http://localhost:8080`
- WebSocket: `ws://localhost:8081`

## Testing

```bash
cd build
ctest --output-on-failure
```

Or use the test script:

```bash
./scripts/run_tests.sh
```

## Project Structure

```
backend/
├── cmake/              # CMake modules
├── config/             # Configuration files
├── proto/              # Protobuf definitions
├── src/
│   ├── core/           # Core systems (TickEngine, Logger, Config)
│   ├── game/           # Game logic (Snake, Food, World, Collision)
│   ├── networking/     # WebSocket and HTTP handling
│   ├── matchmaking/     # Room allocation and matching
│   ├── services/        # External services (Redis, Kafka, DB)
│   ├── storage/         # Data persistence layer
│   ├── utils/           # Utility functions
│   └── api/             # REST API controllers
├── tests/              # Unit tests
└── scripts/            # Build and utility scripts
```

## Protocol Buffers

The project uses Protobuf for message serialization:

- `GameState.proto`: Game world state
- `InputEvent.proto`: Player input events
- `Matchmaking.proto`: Matchmaking requests/responses

Generate C++ code from proto files:

```bash
protoc --cpp_out=. proto/*.proto
```

## Development

### Adding New Features

1. **Game Logic**: Add to `src/game/`
2. **API Endpoints**: Add to `src/api/`
3. **Services**: Add to `src/services/`
4. **Tests**: Add to `tests/`

### Code Style

- Use C++20 features
- Follow RAII principles
- Use smart pointers (`std::shared_ptr`, `std::unique_ptr`)
- Thread-safe where needed
- Add TODO comments for incomplete implementations

## License

[Your License Here]

## Contributing

[Contributing Guidelines]

