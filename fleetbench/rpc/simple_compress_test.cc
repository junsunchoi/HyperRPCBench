// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an " AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <limits.h>
#include <unistd.h>
#include <iostream>

#include <cstdint>
#include <utility>

extern "C" {
#include "rerocc.h"
#include "compress_rocc.h"
#include "helpers.h"
}

int main(void) {
  std::cout << "Enter main\n";
  rr_acquire_single(0, 0);
  rr_set_opc(SNAPPY_COMP_OPCODE, 0);
  size_t tmp0;
  uint8_t* compress_output_region = (uint8_t*)AllocAligned(512<<10, &tmp0);
  ForcePagedInOverride((void*)compress_output_region, tmp0, true);
  std::cout << "Acquired comp\n";

  uint8_t input[1024];
  for (size_t i = 0; i < 1024; i++) {
      input[i] = i;
  }

  std::cout << "Starting comp\n";
  size_t comp_size = SnappyCompress(input, 1024, compress_output_region);
  std::cout << "End comp: " << comp_size << "\n";

  rr_release(0);
  std::cout << "Release. Success\n";
}
