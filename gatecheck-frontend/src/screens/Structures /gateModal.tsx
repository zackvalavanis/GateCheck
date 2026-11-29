import type { GateModalType } from "../../types/types"
import './gateModal.css'
export function GateModal({ show, onClose, gates }: GateModalType) {

  if (!show) {
    return;
  }

  const flights = gates?.flights.map((g) => (
    g
  ))

  const format_time = (minutes: number): string => {
    const hours = Math.floor(minutes / 60);
    const mins = minutes % 60;
    return `${String(hours).padStart(2, '0')}:${String(mins).padStart(2, '0')}`
  }

  return (
    <div className='modal-background' onClick={onClose}>
      <div className='modal-info'>
        <div className="modal-header">
          <p>Gate: {gates?.gate_id}</p>
        </div>

        <div className='flights-info'>
          <table className='table'>
            <thead>
              <tr>
                <td>Airport</td>
                <td>Flight</td>
                <td>Arrival</td>
                <td>Departure</td>
              </tr>
            </thead>
            <tbody>
              {flights?.map((fli) => (
                <tr>
                  <td>{fli.airport}</td>
                  <td>{fli.flight}</td>
                  <td>{format_time(fli.low)}</td>
                  <td>{format_time(fli.high)}</td>
                </tr>
              ))
              }
            </tbody>
          </table>
        </div >
      </div>
      <button onClick={onClose}>Close</button>
    </div>
  )
}